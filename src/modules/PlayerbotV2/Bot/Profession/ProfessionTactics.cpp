// ProfessionTactics - see ProfessionTactics.h.

#include "Bot/Profession/ProfessionTactics.h"
#include "Bot/BotAI.h"
#include "Bot/BotSnapshot.h"
#include "Bot/RecipeDifficulty.h"

#include "Config.h"
#include "CreatureData.h"
#include "DB2Stores.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringFormat.h"
#include "Trainer.h"
#include "UnitDefines.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

namespace Playerbot::ProfessionTactics {

namespace {

// The crafting professions a bot levels by crafting (gathering levels on its own).
constexpr uint16 kCrafting[] = { 164 /*Blacksmithing*/, 165 /*Leatherworking*/, 171 /*Alchemy*/, 197 /*Tailoring*/,
                                 202 /*Engineering*/, 333 /*Enchanting*/, 755 /*Jewelcrafting*/, 773 /*Inscription*/,
                                 185 /*Cooking*/, 129 /*First Aid*/ };

struct Row { uint16 skill = 0; std::string kind; uint16 from = 0, to = 0; uint32 value = 0; };

struct TrainerSpawn
{
    uint32 entry = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f;
    uint32 faction = 0;                    // creature template faction (FactionTemplate id)
    uint32 trainer_id = 0;                 // looked up when used: `.reload trainer` frees the Trainer objects
};

struct Data
{
    std::vector<Row> rows;
    std::unordered_set<uint32> avoid;                             // spell ids
    std::unordered_map<uint32, uint32> vendor_price;              // item -> lowest buy price at a vendor with unlimited stock
    std::unordered_map<uint16, std::vector<TrainerSpawn>> trainers;   // skill line -> spawns of trainers teaching it
};

std::mutex                  g_mtx;
std::shared_ptr<Data const> g_data = std::make_shared<Data const>();

std::shared_ptr<Data const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_data;
}

// A trainer trip per bot (guid low): where it goes and until when; and when the last one for a skill ended (no new trip for that
// skill for kTripCooldownMs, whether it trained or not).
struct Trip
{
    uint16 skill = 0;
    uint32 entry = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f;
    uint32 until = 0;
    uint32 trainer_id = 0;
    bool   rank_only = false;
};
constexpr uint32 kTripMs         = 20u * 60u * 1000u;
constexpr uint32 kTripCooldownMs = 30u * 60u * 1000u;
constexpr float  kTripMaxYd      = 2500.0f;   // same map, a walk or a ride away
struct BotTrips
{
    Trip trip;
    std::unordered_map<uint16, uint32> cooldown_until;   // skill -> ms
    std::unordered_map<uint32, uint32> bad_trainer_until; // trainer entry -> ms: a trip there failed, the next one is tried
};
constexpr uint32 kBadTrainerMs = 6u * 60u * 60u * 1000u;
std::mutex                              g_trip_mtx;
std::unordered_map<uint64, BotTrips>    g_trips;

// The recipe / reagent part of the plan per bot, worked out again every kPlanMs (it walks every known recipe).
constexpr uint32 kPlanMs = 10u * 1000u;
struct CachedPlan
{
    uint32 until = 0;
    std::vector<ProfessionPlanState::Craft> crafts;
    std::vector<ProfessionPlanState::Buy>   buys;
    uint16 trip_skill = 0;
    bool   trip_rank_only = false;
};
std::mutex                              g_plan_mtx;
std::unordered_map<uint64, CachedPlan>  g_plans;

// Secondary professions (Cooking, First Aid) are levelled with what the bot has, never with a trainer trip.
bool Secondary(uint16 skill) { return skill == 185 || skill == 129; }

bool Before(uint32 now, uint32 until) { return int32(until - now) > 0; }

uint64 GoldReserve(Player const* p)
{
    return 10000ull + uint64(p->GetLevel()) * 2000ull;   // 1g + 20s a level kept for repairs and food
}

// Something this trainer teaches the bot now, for `skill`: not known, the skill and level it asks for reached, affordable. When
// `rank_only`, only a spell that asks for the skill near its cap (the next rank: Journeyman at 50, Expert at 125, Artisan at 200).
bool TeachesNow(Trainer::Trainer const& t, Player* p, uint16 skill, uint16 value, uint16 max, bool rank_only, uint64 money)
{
    for (Trainer::Spell const& sp : t.GetSpells())
    {
        if (!sp.ReqSkillLine || Player::GetClassicProfessionSkill(sp.ReqSkillLine) != skill || sp.ReqSkillRank > value ||
            sp.ReqLevel > p->GetLevel())
            continue;
        if (p->HasSpell(sp.SpellId) || sp.MoneyCost > money)
            continue;
        // What the trainer itself checks (Trainer::GetSpellState): the class / race, and the spells it asks for first (a
        // specialisation, the rank before).
        if (!p->IsSpellFitByClassAndRace(sp.SpellId))
            continue;
        bool abilities = true;
        for (uint32 req : sp.ReqAbility)
            if (req && !p->HasSpell(req))
                abilities = false;
        if (!abilities)
            continue;
        if (rank_only && sp.ReqSkillRank + 30 < max)
            continue;
        SpellInfo const* info = sSpellMgr->GetSpellInfo(sp.SpellId, DIFFICULTY_NONE);
        if (!info)
            continue;
        // A learn spell (a rank) whose spell the bot already has is nothing new.
        bool known_all = info->HasEffect(SPELL_EFFECT_LEARN_SPELL);
        for (SpellEffectInfo const& eff : info->GetEffects())
            if (eff.IsEffect(SPELL_EFFECT_LEARN_SPELL) && !p->HasSpell(eff.TriggerSpell))
                known_all = false;
        if (known_all)
            continue;
        return true;
    }
    return false;
}

} // namespace

void Load()
{
    auto data = std::make_shared<Data>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT skill_line, kind, from_skill, to_skill, value FROM `{}`.playerbot_v2_profession_tactic WHERE enabled <> 0 ORDER BY id",
            shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            Row r;
            r.skill = uint16(f[0].GetUInt32());
            r.kind  = f[1].GetString();
            r.from  = uint16(f[2].GetUInt32());
            r.to    = uint16(f[3].GetUInt32());
            r.value = f[4].GetUInt32();
            if (!sSpellMgr->GetSpellInfo(r.value, DIFFICULTY_NONE))
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] profession tactic: spell {} does not exist, row skipped.", r.value);
                continue;
            }
            if (r.kind == "avoid")
                data->avoid.insert(r.value);
            else if (r.kind != "prefer")
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] profession tactic: unknown kind '{}', row skipped.", r.kind);
                continue;
            }
            data->rows.push_back(std::move(r));
        } while (res->NextRow());
    }

    // Vendor reagents: every item some vendor sells for gold with unlimited stock, at its lowest price.
    std::unordered_map<uint32, uint32> trainer_of;   // creature entry -> trainer id
    for (auto const& [entry, tpl] : sObjectMgr->GetCreatureTemplates())
    {
        if (VendorItemData const* v = sObjectMgr->GetNpcVendorItemList(entry))
            for (VendorItem const& vi : v->m_items)
            {
                if (vi.Type != 1 /*ITEM_VENDOR_TYPE_ITEM*/ || vi.maxcount != 0 || vi.ExtendedCost != 0)
                    continue;
                ItemTemplate const* it = sObjectMgr->GetItemTemplate(vi.item);
                if (!it)
                    continue;
                uint32 const price = it->GetBuyPrice();
                auto [pos, fresh] = data->vendor_price.try_emplace(vi.item, price);
                if (!fresh && price < pos->second)
                    pos->second = price;
            }
        if (uint32 tid = sObjectMgr->GetCreatureDefaultTrainer(entry))
            if (Trainer::Trainer const* t = sObjectMgr->GetTrainer(tid); t && t->GetType() == Trainer::Type::Tradeskill)
                trainer_of[entry] = tid;
    }
    // Trainer spawns, per skill line they teach.
    for (auto const& [spawn, cd] : sObjectMgr->GetAllCreatureData())
    {
        auto it = trainer_of.find(cd.id);
        if (it == trainer_of.end())
            continue;
        Trainer::Trainer const* t = sObjectMgr->GetTrainer(it->second);
        CreatureTemplate const* tpl = sObjectMgr->GetCreatureTemplate(cd.id);
        if (!t || !tpl)
            continue;
        std::unordered_set<uint16> skills;
        // Classic recipe rows name the child line ("Classic Leatherworking"): keyed by the profession the bot has.
        for (Trainer::Spell const& sp : t->GetSpells())
            if (sp.ReqSkillLine)
                skills.insert(uint16(Player::GetClassicProfessionSkill(sp.ReqSkillLine)));
        for (uint16 sk : skills)
        {
            TrainerSpawn ts;
            ts.entry = cd.id;
            ts.map = cd.mapId;
            ts.x = cd.spawnPoint.GetPositionX();
            ts.y = cd.spawnPoint.GetPositionY();
            ts.z = cd.spawnPoint.GetPositionZ();
            ts.faction = tpl->faction;
            ts.trainer_id = it->second;
            data->trainers[sk].push_back(ts);
        }
    }

    std::size_t const rows = data->rows.size(), items = data->vendor_price.size(), skills = data->trainers.size();
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_data = std::move(data);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Profession tactics: {} row(s), {} vendor reagent(s), trainers for {} skill line(s).",
        rows, items, skills);
}

std::size_t Count()
{
    return Current()->rows.size();
}

bool IsAvoided(uint32 spell)
{
    return Current()->avoid.count(spell) != 0;
}

void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap)
{
    ProfessionPlanState& out = snap.profession_plan;
    out.reset();
    if (!bot || !bot->IsInWorld())
        return;
    auto d = Current();
    uint64 const money = bot->GetMoney();
    uint64 const reserve = GoldReserve(bot);
    uint64 budget = money > reserve ? money - reserve : 0;

    auto have = [&](uint32 item) -> uint32 { return bot->GetItemCount(item, false); };

    uint16 trip_skill = 0;
    bool   trip_rank_only = false;
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    bool cached = false;
    {
        std::lock_guard<std::mutex> lock(g_plan_mtx);
        auto it = g_plans.find(low);
        if (it != g_plans.end() && Before(now, it->second.until))
        {
            out.crafts = it->second.crafts;
            out.buys = it->second.buys;
            trip_skill = it->second.trip_skill;
            trip_rank_only = it->second.trip_rank_only;
            cached = true;
        }
    }

    for (uint16 skill : kCrafting)
    {
        if (cached)
            break;
        if (!bot->HasSkill(skill))
            continue;
        // The pure value, as the server colours recipes by it (Player::UpdateCraftSkill), without racial or temporary bonuses.
        uint16 const value = bot->GetPureSkillValue(skill);
        uint16 const max = bot->GetPureMaxSkillValue(skill);
        if (value == 0)
            continue;
        bool const capped = value >= max && max < 300;
        if (capped || value >= max)
        {
            // Nothing to craft or buy at the cap: the next rank first (a trip below).
            if (capped && !trip_skill && !Secondary(skill))
            {
                trip_skill = skill;
                trip_rank_only = true;
            }
            continue;
        }

        // The recipe to craft for skill.
        uint32 best = 0;
        int    best_score = std::numeric_limits<int>::min();
        uint32 best_vendor_cost = 0;
        for (uint32 spell_id : snap.spellbook.known_recipes)
        {
            RecipeMeta const* meta = FindRecipeMeta(spell_id);
            if (!meta || meta->skill_line_id != skill || d->avoid.count(spell_id))
                continue;
            RecipeColor const c = ResolveRecipeColor(spell_id, value);
            if (c == RecipeColor::Gray || c == RecipeColor::Unknown)
                continue;
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell_id, DIFFICULTY_NONE);
            if (!info)
                continue;
            bool in_bags = true, buyable = true;
            uint64 vendor_cost = 0;
            for (uint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
            {
                if (info->Reagent[i] <= 0 || info->ReagentCount[i] <= 0)
                    continue;
                uint32 const item = uint32(info->Reagent[i]);
                uint32 const need = uint32(info->ReagentCount[i]);
                if (have(item) >= need)
                    continue;
                in_bags = false;
                auto vp = d->vendor_price.find(item);
                if (vp == d->vendor_price.end())
                    buyable = false;
                else
                    vendor_cost += uint64(vp->second) * (need - have(item));
            }
            int score = 0;
            for (Row const& r : d->rows)
                if (r.kind == "prefer" && r.skill == skill && r.value == spell_id && value >= r.from && value < r.to)
                    score += 1000;
            score += c == RecipeColor::Orange ? 300 : c == RecipeColor::Yellow ? 200 : 100;
            score += in_bags ? 50 : buyable ? 25 : 0;
            if (score > best_score || (score == best_score && vendor_cost < best_vendor_cost))
            {
                best = spell_id;
                best_score = score;
                best_vendor_cost = uint32(std::min<uint64>(vendor_cost, std::numeric_limits<uint32>::max()));
            }
        }
        if (best)
        {
            out.crafts.push_back({ skill, best });
            // Vendor reagents for the crafts left before the recipe turns green (it gives a point a craft while orange, about
            // every other while yellow): 10 crafts at most, within the budget.
            RecipeMeta const* meta = FindRecipeMeta(best);
            int const green_at = meta ? (meta->trivial_low + meta->trivial_high) / 2 : value + 5;
            uint32 const crafts = uint32(std::clamp(green_at - int(value), 1, 10));
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(best, DIFFICULTY_NONE))
                for (uint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
                {
                    if (info->Reagent[i] <= 0 || info->ReagentCount[i] <= 0)
                        continue;
                    uint32 const item = uint32(info->Reagent[i]);
                    auto vp = d->vendor_price.find(item);
                    if (vp == d->vendor_price.end())
                        continue;
                    uint32 const want = uint32(info->ReagentCount[i]) * crafts;
                    uint32 const got = have(item);
                    if (got >= want)
                        continue;
                    uint32 count = want - got;
                    if (vp->second)
                        count = uint32(std::min<uint64>(count, budget / vp->second));
                    if (count == 0)
                        continue;
                    budget -= uint64(count) * vp->second;
                    out.buys.push_back({ item, count });
                }
        }

        // A trainer trip when nothing known still gives skill (the rank cap is handled above). The first such skill wins.
        if (!trip_skill && !Secondary(skill) && !best)
        {
            trip_skill = skill;
            trip_rank_only = false;
        }
    }

    // Which vendor in sight stocks each reagent, now (VendorRules buys only there).
    for (ProfessionPlanState::Buy& b : out.buys)
    {
        b.vendor = 0;
        for (NearbyUnit const& u : snap.combat.nearby_friends)
        {
            if (!(u.npc_flags & UNIT_NPC_FLAG_VENDOR))
                continue;
            if (VendorItemData const* stock = sObjectMgr->GetNpcVendorItemList(u.entry))
                for (VendorItem const& vi : stock->m_items)
                    if (vi.item == b.item && vi.Type == 1 && vi.ExtendedCost == 0 && vi.maxcount == 0)
                    {
                        b.vendor = u.entry;
                        break;
                    }
            if (b.vendor)
                break;
        }
    }

    if (!cached)
    {
        std::lock_guard<std::mutex> lock(g_plan_mtx);
        CachedPlan& cp = g_plans[low];
        cp.until = now + kPlanMs;
        cp.crafts = out.crafts;
        cp.buys = out.buys;
        cp.trip_skill = trip_skill;
        cp.trip_rank_only = trip_rank_only;
    }

    // ---- Trainer trip ----
    if (!ai)
        return;
    std::lock_guard<std::mutex> lock(g_trip_mtx);
    BotTrips& bt = g_trips[low];
    Trip& trip = bt.trip;
    // A trip is for a world bot on its own; a fight or a death on the way does not end it (the travel goal picks up again after).
    bool const stays_free = !bot->GetGroup() && snap.owner_guid.IsEmpty() && !bot->GetMap()->Instanceable();
    FactionTemplateEntry const* mine = bot->GetFactionTemplateEntry();
    auto teaches = [&](uint32 trainer_id, uint16 skill, bool rank_only) -> bool
    {
        Trainer::Trainer const* t = sObjectMgr->GetTrainer(trainer_id);
        return t && TeachesNow(*t, bot, skill, bot->GetPureSkillValue(skill), bot->GetPureMaxSkillValue(skill), rank_only, money);
    };

    if (trip.entry)
    {
        auto const mt = ai->manual_travel();
        bool const ours = mt.set && mt.map_id == trip.map && std::fabs(mt.x - trip.x) < 1.f && std::fabs(mt.y - trip.y) < 1.f;
        bool const other_goal = mt.set && !ours;   // an admin's `.playerbot goto`: it wins
        // Trained: idle:profession_trainer emitted trainer_buy_all at this trainer (its TrainerLearn retry is noted).
        bool trained = false, in_sight = false;
        for (NearbyUnit const& u : snap.combat.nearby_friends)
        {
            if (u.entry != trip.entry)
                continue;
            in_sight = true;
            if (std::hypot(u.x - bot->GetPositionX(), u.y - bot->GetPositionY()) <= 10.0f &&
                ai->action_recently_tried(BotAI::ActionKind::TrainerLearn, u.guid.GetCounter(), now))
            {
                trained = true;
                break;
            }
        }
        // At the spawn point with no trainer in sight (dead, despawned, an event NPC): this trip is over.
        bool const absent = !in_sight && std::hypot(bot->GetPositionX() - trip.x, bot->GetPositionY() - trip.y) <= 6.0f;
        bool const timed_out = !Before(now, trip.until) || absent;
        if (trained || timed_out || !stays_free || other_goal || bot->GetMapId() != trip.map)
        {
            bt.cooldown_until[trip.skill] = now + kTripCooldownMs;
            // A trainer the bot could not reach, or one that still has the same lesson after training (the server refused it):
            // the next trip goes to another one.
            bool const failed = timed_out || (trained && teaches(trip.trainer_id, trip.skill, trip.rank_only));
            if (failed)
                bt.bad_trainer_until[trip.entry] = now + kBadTrainerMs;
            TC_LOG_INFO("playerbot.v2", "[profession_trip] {} trip to trainer {} for skill {} ended ({}).", bot->GetName(), trip.entry,
                trip.skill, trained ? (failed ? "trained, refused" : "trained") : timed_out ? "gave up" : "called away");
            if (ours)
                ai->clear_manual_travel();
            trip = Trip{};
        }
        else
        {
            out.trip_valid = true;
            out.trip_skill = trip.skill;
            out.trip_entry = trip.entry;
            out.trip_x = trip.x;
            out.trip_y = trip.y;
            out.trip_z = trip.z;
            return;
        }
    }
    if (!trip_skill || !stays_free || bot->IsInCombat() || !bot->IsAlive() || bot->GetLevel() < 5 || ai->manual_travel().set)
        return;
    if (auto cd = bt.cooldown_until.find(trip_skill); cd != bt.cooldown_until.end() && Before(now, cd->second))
        return;
    auto ts = d->trainers.find(trip_skill);
    if (ts == d->trainers.end())
        return;
    TrainerSpawn const* best = nullptr;
    float best_d = kTripMaxYd;
    for (TrainerSpawn const& t : ts->second)
    {
        if (t.map != bot->GetMapId())
            continue;
        float const dist = std::hypot(bot->GetPositionX() - t.x, bot->GetPositionY() - t.y);
        if (dist >= best_d)
            continue;
        if (auto bad = bt.bad_trainer_until.find(t.entry); bad != bt.bad_trainer_until.end() && Before(now, bad->second))
            continue;
        FactionTemplateEntry const* theirs = sFactionTemplateStore.LookupEntry(t.faction);
        if (!mine || !theirs || theirs->IsHostileTo(mine) || !(theirs->IsFriendlyTo(mine) || theirs->IsNeutralToAll()))
            continue;
        if (!teaches(t.trainer_id, trip_skill, trip_rank_only))
            continue;
        best = &t;
        best_d = dist;
    }
    if (!best)
    {
        bt.cooldown_until[trip_skill] = now + kTripCooldownMs;   // nothing to learn within reach: ask again later
        return;
    }
    trip.skill = trip_skill;
    trip.entry = best->entry;
    trip.trainer_id = best->trainer_id;
    trip.rank_only = trip_rank_only;
    trip.map = best->map;
    trip.x = best->x;
    trip.y = best->y;
    trip.z = best->z;
    trip.until = now + kTripMs;
    ai->set_manual_travel(best->map, best->x, best->y, best->z);
    TC_LOG_INFO("playerbot.v2", "[profession_trip] {} goes to trainer {} ({:.0f} y) for skill {} at {}/{} ({}).", bot->GetName(),
        best->entry, best_d, trip_skill, bot->GetPureSkillValue(trip_skill), bot->GetPureMaxSkillValue(trip_skill),
        trip_rank_only ? "next rank" : "new recipes");
    out.trip_valid = true;
    out.trip_skill = trip.skill;
    out.trip_entry = trip.entry;
    out.trip_x = trip.x;
    out.trip_y = trip.y;
    out.trip_z = trip.z;
}

} // namespace Playerbot::ProfessionTactics
