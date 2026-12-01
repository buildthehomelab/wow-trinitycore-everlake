// OutdoorEliteTactics - see OutdoorEliteTactics.h.

#include "Bot/World/OutdoorEliteTactics.h"
#include "Bot/BotAI.h"
#include "Bot/BotSnapshot.h"
#include "Bot/ChannelChat.h"
#include "Bot/DeathHotspots.h"
#include "Bot/BotRegistry.h"
#include "Fleet/OwnerRegistry.h"
#include "Services.h"

#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "MapManager.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SharedDefines.h"
#include "World.h"
#include "StringFormat.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <list>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace Playerbot::OutdoorEliteTactics {

namespace {

struct Spawn
{
    ObjectGuid::LowType id = 0;
    uint32 map = 0;
};

struct Row
{
    uint32 id = 0;
    uint32 entry = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, radius = 40.f;
    uint32 share = 0;
    uint8  level_min = 1, level_max = 255;
    uint32 linger_ms = 20u * 60u * 1000u;
    uint32 size = 3;
    uint32 value = 0;
    std::string note;
    // A rare (kind `rare`, kept with the group rows): what is said when it is seen up, and when more are wanted.
    bool   rare = false;
    bool   rare_elite = false;
    std::string spot, lfg;
    uint32 faction = 0;          // the creature's faction template: a bot it is friendly to leaves it be (0 = hostile to all)
    std::vector<Spawn> spawns;   // wanderer, group and rare rows
};

struct Table
{
    std::vector<Row> areas, wanderers, groups;
    std::size_t rows = 0;
    std::size_t rares = 0;
};

// What Tick saw.
struct LiveWanderer
{
    uint32 entry = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 0.f;
    uint8  safe_level = 0;
    uint32 faction = 0;
};
struct LiveGroup
{
    uint32 row = 0;              // the group row id
    uint32 entry = 0;
    ObjectGuid::LowType spawn = 0;
    uint32 map = 0;
    ObjectGuid guid;
    float  x = 0.f, y = 0.f, z = 0.f;
    bool   engaged = false;      // a real player fights it
    bool   pull = false;         // the bots waiting by it pull it now
    bool   held = false;         // a rare just seen up: left to the players a while (no bot sets off for it yet)
    uint32 faction = 0;
};
struct Live
{
    std::vector<LiveWanderer> wanderers;
    std::vector<LiveGroup> groups;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();
std::shared_ptr<Live const>  g_live = std::make_shared<Live const>();

std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}
std::shared_ptr<Live const> CurrentLive()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_live;
}

bool Before(uint32 now, uint32 until) { return int32(until - now) > 0; }

uint32 Roll(uint64 bot_low, uint32 salt)
{
    uint64 h = bot_low * 0x9E3779B97F4A7C15ull ^ (uint64(salt) << 20) ^ uint64(GameTime::GetGameTime() / (6 * 3600));
    h ^= h >> 30;
    h *= 0xBF58476D1CE4E5B9ull;
    h ^= h >> 27;
    return uint32(h % 100);
}

uint64 AreaKey(uint32 row_id) { return (uint64(0x4F454C41u) << 32) | row_id; }   // "OELA"
std::vector<uint64> g_area_keys;   // the area zones set by the last Load (world thread)

bool IsBot(ObjectGuid const& g)
{
    return Services::Registry().has(BotId(g.GetCounter()));
}

constexpr uint32 kSeenMs = 15000;                // a waiter not built for this long (logged out, unloaded) no longer counts
constexpr uint32 kCalloutEveryMs = 10u * 60u * 1000u;
constexpr uint32 kDoneMs = 6u * 3600u * 1000u;
constexpr uint32 kRareHoldMs = 10u * 60u * 1000u;   // a rare is the players' for this long after it is seen up (the callout's time)
constexpr uint32 kRareForgetMs = 30u * 60u * 1000u;
constexpr float  kRareDodge = 35.f;                // how near a rare elite comes before a bot under its level steps away

struct BotVisit
{
    uint32 row = 0;                   // 0 = none
    uint32 entry = 0;
    ObjectGuid::LowType spawn = 0;
    uint32 travel_until = 0;
    uint32 linger_until = 0;
    uint32 seen_ms = 0;
    bool   ready = false;             // there, alive and fit to fight (health, mana): counts toward the group
    float  wx = 0.f, wy = 0.f, wz = 0.f;
    std::unordered_map<uint32, uint32> done_until;   // row id -> ms
};
std::mutex                            g_bots_mtx;   // the snapshot builds may run on the build pool
std::unordered_map<uint64, BotVisit>  g_bots;

// Tick's own memory (world thread only).
std::unordered_map<ObjectGuid::LowType, uint32> g_pull_until;   // spawn -> ms: the waiters pull it
std::unordered_map<ObjectGuid::LowType, uint32> g_last_call;    // spawn -> ms of the last call for more
std::unordered_map<ObjectGuid::LowType, uint32> g_pull_rest;    // spawn -> ms: a pull ran out without a kill, no new one before then
// A rare's spawn, while it lives (its grid may unload and load again with a new creature): kept until it is seen dead or not seen
// for kRareForgetMs.
std::unordered_map<ObjectGuid::LowType, uint32> g_first_up;     // rare spawn -> ms it was first seen up this time
std::unordered_map<ObjectGuid::LowType, uint32> g_rare_seen;    // rare spawn -> ms it was last seen up
std::unordered_set<ObjectGuid::LowType>         g_spotted;      // the rare spawns called out in General (once a life)

void Fill(std::string& text, std::string const& tag, std::string const& value)
{
    for (std::size_t p = text.find(tag); p != std::string::npos; p = text.find(tag, p + value.size()))
        text.replace(p, tag.size(), value);
}

std::string WithNeed(std::string text, uint32 need)
{
    Fill(text, "{need}", std::to_string(need));
    return text;
}

// The words for a rare: the row's own, or one of these. {name} its name, {area} where it is, {need} how many more are wanted.
char const* const kSpotWords[] = {
    "{name} is up at {area}",
    "rare {name} spotted near {area}",
    "{name} up in {area} if anyone wants it",
    "heads up, {name} at {area}",
};
char const* const kLfgWords[] = {
    "LF{need}M {name} at {area}",
    "anyone for {name}? at {area}, need {need} more",
    "{need} more for {name} at {area}?",
};

std::string RareText(std::string const& own, char const* const* words, std::size_t n, Creature const* c, uint32 need)
{
    std::string text = !own.empty() ? own : std::string(words[urand(0, uint32(n) - 1)]);
    std::string area = "here";
    if (AreaTableEntry const* a = sAreaTableStore.LookupEntry(c->GetAreaId()))
        if (char const* nm = a->AreaName[sWorld->GetDefaultDbcLocale()]; nm && *nm)
            area = nm;
    Fill(text, "{name}", c->GetName());
    Fill(text, "{area}", area);
    return WithNeed(std::move(text), need);
}

} // namespace

void Load()
{
    auto t = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT id, entry, kind, map, x, y, radius, share, level_min, level_max, linger_min, size, value, note "
            "FROM `{}`.playerbot_v2_outdoor_elite_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            Row r;
            r.id = f[0].GetUInt32();
            r.entry = f[1].GetUInt32();
            std::string const kind = f[2].GetString();
            r.map = f[3].GetUInt32();
            r.x = f[4].GetFloat();
            r.y = f[5].GetFloat();
            r.radius = std::max(5.f, f[6].GetFloat());
            r.share = std::min<uint32>(f[7].GetUInt32(), 100);
            r.level_min = uint8(std::min<uint32>(f[8].GetUInt32(), 255));
            r.level_max = uint8(std::min<uint32>(f[9].GetUInt32(), 255));
            r.linger_ms = std::clamp<uint32>(f[10].GetUInt32(), 1, 24 * 60) * 60u * 1000u;
            r.size = std::clamp<uint32>(f[11].GetUInt32(), 1, 10);
            r.value = f[12].GetUInt32();
            r.note = f[13].GetString();
            if (kind == "area")
                t->areas.push_back(std::move(r));
            else if (kind == "wanderer")
                t->wanderers.push_back(std::move(r));
            else if (kind == "group")
                t->groups.push_back(std::move(r));
            else if (kind == "rare")
            {
                CreatureTemplate const* ct = sObjectMgr->GetCreatureTemplate(r.entry);
                if (!ct)
                {
                    TC_LOG_WARN("server.loading", "[PlayerbotV2] outdoor elite tactic {}: creature {} does not exist, row skipped.", r.id, r.entry);
                    continue;
                }
                r.rare = true;
                r.rare_elite = ct->Classification == CreatureClassifications::RareElite;
                // `note` is "what is said when it is seen up|what is said when more are wanted"; empty = the usual words.
                std::size_t const bar = r.note.find('|');
                r.spot = r.note.substr(0, bar);
                r.lfg = bar == std::string::npos ? std::string() : r.note.substr(bar + 1);
                t->groups.push_back(std::move(r));
                ++t->rares;
            }
            else
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] outdoor elite tactic {}: kind '{}' is not understood, row skipped.", r.id, kind);
                continue;
            }
            ++t->rows;
        } while (res->NextRow());
    }

    // The spawns of the wanderer and group elites, on the continents.
    std::unordered_map<uint32, std::vector<Spawn>> spawns;
    for (Row const& r : t->wanderers)
        spawns[r.entry];
    for (Row const& r : t->groups)
        spawns[r.entry];
    for (auto const& [id, data] : sObjectMgr->GetAllCreatureData())
        if (auto it = spawns.find(data.id); it != spawns.end())
            if (MapEntry const* me = sMapStore.LookupEntry(data.mapId); me && !me->Instanceable())
                it->second.push_back(Spawn{ id, uint32(data.mapId) });
    for (std::vector<Row>* rows : { &t->wanderers, &t->groups })
        for (auto it = rows->begin(); it != rows->end();)
        {
            it->spawns = spawns[it->entry];
            if (CreatureTemplate const* ct = sObjectMgr->GetCreatureTemplate(it->entry))
                it->faction = ct->faction;
            if (it->spawns.empty())
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] outdoor elite tactic {}: creature {} has no open-world spawn, row skipped.",
                            it->id, it->entry);
                --t->rows;
                if (it->rare)
                    --t->rares;
                it = rows->erase(it);
            }
            else
                ++it;
        }

    // The area zones: the old ones go, the new ones are set (a bot alone under the level keeps out).
    for (uint64 k : g_area_keys)
        DeathHotspots::Instance().ClearZone(k);
    g_area_keys.clear();
    for (Row const& r : t->areas)
    {
        DeathHotspots::Instance().SetZone(AreaKey(r.id), r.map, r.x, r.y, r.radius, r.level_min, /*solo_only*/ true);
        g_area_keys.push_back(AreaKey(r.id));
    }

    std::size_t const n = t->rows, na = t->areas.size(), nw = t->wanderers.size(), nr = t->rares, ng = t->groups.size() - t->rares;
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(t);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} outdoor elite tactic row(s) for the bots ({} areas, {} wanderers, {} group elites, "
                "{} rares).", n, na, nw, ng, nr);
}

std::size_t Count()
{
    return Current()->rows;
}

void Tick(uint32 now_ms)
{
    auto t = Current();
    auto live = std::make_shared<Live>();
    time_t const now_s = GameTime::GetGameTime();

    auto living = [&](Map* map, ObjectGuid::LowType spawn) -> Creature*
    {
        auto bounds = map->GetCreatureBySpawnIdStore().equal_range(spawn);
        for (auto itr = bounds.first; itr != bounds.second; ++itr)
            if (itr->second->IsAlive() && itr->second->IsInWorld())
                return itr->second;
        return nullptr;
    };

    // The roaming elites in a loaded grid: where they are now.
    for (Row const& r : t->wanderers)
        for (Spawn const& sp : r.spawns)
        {
            Map* map = sMapMgr->FindMap(sp.map, 0);
            Creature* c = map ? living(map, sp.id) : nullptr;
            if (!c)
                continue;
            live->wanderers.push_back(LiveWanderer{ r.entry, sp.map, c->GetPositionX(), c->GetPositionY(), c->GetPositionZ(), r.radius,
                                                    r.level_min, 0 });   // dodged whatever its faction, as before
        }

    // Who waits by which group elite (arrived, seen lately).
    std::unordered_map<ObjectGuid::LowType, std::vector<uint64>> waiting;
    {
        std::lock_guard<std::mutex> lock(g_bots_mtx);
        for (auto const& [low, bv] : g_bots)
            if (bv.row && bv.ready && Before(now_ms, bv.seen_ms + kSeenMs))
                waiting[bv.spawn].push_back(low);
    }

    std::unordered_set<ObjectGuid::LowType> up;
    for (Row const& r : t->groups)
        for (Spawn const& sp : r.spawns)
        {
            Map* map = sMapMgr->FindMap(sp.map, 0);
            if (!map)
                continue;
            Creature* c = living(map, sp.id);
            if (!c)
            {
                if (r.rare && map->GetCreatureRespawnTime(sp.id) > 0)
                {
                    // Dead (its respawn is set): the next life is a new rare - a new callout, a new hold.
                    g_first_up.erase(sp.id);
                    g_rare_seen.erase(sp.id);
                    g_spotted.erase(sp.id);
                }
                continue;   // dead, or its grid unloaded (nobody near: no bot is waiting there either)
            }
            up.insert(sp.id);
            LiveGroup l;
            l.row = r.id;
            l.entry = r.entry;
            l.spawn = sp.id;
            l.map = sp.map;
            l.guid = c->GetGUID();
            l.x = c->GetPositionX();
            l.y = c->GetPositionY();
            l.z = c->GetPositionZ();
            l.faction = r.faction;
            if (r.rare)
            {
                g_rare_seen[sp.id] = now_ms;
                uint32 const first = g_first_up.emplace(sp.id, now_ms).first->second;
                l.held = Before(now_ms, first + kRareHoldMs);
                // A rare elite walks where it likes: a bot under its level steps out of its way, as from a roaming elite. Under the
                // level = up to the top of the hunters' range (the bots that come for it do not run from it).
                if (r.rare_elite)
                    live->wanderers.push_back(LiveWanderer{ r.entry, sp.map, l.x, l.y, l.z, kRareDodge,
                                                            uint8(std::min<uint32>(uint32(r.level_max) + 1, 255)), r.faction });
                // Seen up: a free world bot near it, of a side it is an enemy to, tells the zone (once a creature; none near: next time).
                if (!g_spotted.count(sp.id))
                {
                    std::list<Player*> near;
                    c->GetPlayerListInGrid(near, 60.f);
                    for (Player* p : near)
                    {
                        if (!p || !IsBot(p->GetGUID()) || p->GetGroup() || !p->IsAlive() || !p->IsValidAttackTarget(c))
                            continue;
                        if (Services::Owners().OwnerCharacter(BotId(p->GetGUID().GetCounter())))
                            continue;   // a companion: its owner speaks for the group
                        ::Playerbot::V2::ChannelChat::Post(BotId(p->GetGUID().GetCounter()), 1,
                                                           RareText(r.spot, kSpotWords, std::size(kSpotWords), c, 0),
                                                           GameTime::GetGameTimeMS() + urand(2000, 8000));
                        g_spotted.insert(sp.id);
                        TC_LOG_INFO("playerbot.v2", "[outdoor_elite] {} calls out rare {} ({}).", p->GetName(), c->GetName(), r.entry);
                        break;
                    }
                }
            }
            if (c->IsInCombat())
            {
                Unit const* v = c->GetVictim();
                l.engaged = v && v->GetTypeId() == TYPEID_PLAYER && !IsBot(v->GetGUID());
                for (Unit const* a : c->getAttackers())
                    if (!l.engaged && a && a->GetTypeId() == TYPEID_PLAYER && !IsBot(a->GetGUID()))
                        l.engaged = true;
            }
            std::vector<uint64> const& w = waiting[sp.id];
            auto pu = g_pull_until.find(sp.id);
            if (pu != g_pull_until.end() && !Before(now_ms, pu->second))
            {
                // The pull is over without a kill (it left combat, or it could not be reached): rest a while before another, so the
                // waiters' wait can run out instead of pulling again and again.
                g_pull_until.erase(pu);
                pu = g_pull_until.end();
                g_pull_rest[sp.id] = now_ms + 5u * 60u * 1000u;
            }
            // A real player near it: it is his to pull (the bots help once he fights it), also when he walks up after the call.
            bool player_near = false;
            if (!c->IsInCombat() && (pu != g_pull_until.end() || w.size() >= r.size))
            {
                std::list<Player*> near;
                c->GetPlayerListInGrid(near, 60.f);
                for (Player* p : near)
                    if (p && p->IsAlive() && !IsBot(p->GetGUID()))
                        player_near = true;
            }
            if (pu != g_pull_until.end() && player_near)
            {
                g_pull_until.erase(pu);
                pu = g_pull_until.end();
            }
            auto const rest = g_pull_rest.find(sp.id);
            bool const resting = rest != g_pull_rest.end() && Before(now_ms, rest->second);
            if (pu == g_pull_until.end() && !c->IsInCombat() && w.size() >= r.size && !resting && !l.held)
            {
                if (!player_near)
                {
                    pu = g_pull_until.emplace(sp.id, now_ms + 90u * 1000u).first;
                    TC_LOG_INFO("playerbot.v2", "[outdoor_elite] {} bots pull {} ({}).", uint32(w.size()), c->GetName(), r.entry);
                }
            }
            else if (pu != g_pull_until.end() && c->IsInCombat())
                pu->second = now_ms + 90u * 1000u;   // the fight goes on
            l.pull = pu != g_pull_until.end();

            // Short of a group: one of the waiters asks for more in General, now and then.
            if (!l.pull && !l.engaged && !w.empty() && w.size() < r.size && (r.rare || !r.note.empty()))
            {
                auto lc = g_last_call.find(sp.id);
                if (lc == g_last_call.end() || !Before(now_ms, lc->second + kCalloutEveryMs))
                {
                    uint64 const who = w[urand(0, uint32(w.size()) - 1)];
                    uint32 const need = r.size - uint32(w.size());
                    ::Playerbot::V2::ChannelChat::Post(BotId(who), 1,
                                                       r.rare ? RareText(r.lfg, kLfgWords, std::size(kLfgWords), c, need) : WithNeed(r.note, need),
                                                       GameTime::GetGameTimeMS() + urand(1000, 6000));
                    g_last_call[sp.id] = now_ms;
                }
            }
            live->groups.push_back(l);
        }
    // The spawns no longer up: their pulls and calls are over.
    for (auto it = g_pull_until.begin(); it != g_pull_until.end();)
        it = up.count(it->first) ? std::next(it) : g_pull_until.erase(it);
    for (auto it = g_pull_rest.begin(); it != g_pull_rest.end();)
        it = up.count(it->first) && Before(now_ms, it->second) ? std::next(it) : g_pull_rest.erase(it);
    for (auto it = g_last_call.begin(); it != g_last_call.end();)
        it = up.count(it->first) || Before(now_ms, it->second + kCalloutEveryMs) ? std::next(it) : g_last_call.erase(it);
    // A rare not seen for a long while (its grid unloaded, or the row went): forget it.
    for (auto it = g_rare_seen.begin(); it != g_rare_seen.end();)
    {
        if (Before(now_ms, it->second + kRareForgetMs))
        {
            ++it;
            continue;
        }
        g_first_up.erase(it->first);
        g_spotted.erase(it->first);
        it = g_rare_seen.erase(it);
    }

    std::lock_guard<std::mutex> lock(g_mtx);
    g_live = std::move(live);
}

void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap)
{
    OutdoorEliteState& out = snap.outdoor_elite;
    out.reset();
    if (!bot || !bot->IsInWorld() || !ai)
        return;
    auto t = Current();
    if (t->wanderers.empty() && t->groups.empty())
        return;
    auto live = CurrentLive();
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    bool const free_bot = !bot->GetGroup() && snap.owner_guid.IsEmpty() && !bot->GetMap()->Instanceable() && !bot->InBattleground();
    uint8 const level = bot->GetLevel();
    uint32 const map_id = bot->GetMapId();
    float const bx = bot->GetPositionX(), by = bot->GetPositionY(), bz = bot->GetPositionZ();
    // A creature of this faction template: one the bot may fight (not friendly to it), one that comes for it (hostile).
    FactionTemplateEntry const* const own = bot->GetFactionTemplateEntry();
    auto may_fight = [&](uint32 faction)
    {
        FactionTemplateEntry const* f = faction ? sFactionTemplateStore.LookupEntry(faction) : nullptr;
        return !f || !own || !f->IsFriendlyTo(own);
    };
    auto hostile = [&](uint32 faction)
    {
        FactionTemplateEntry const* f = faction ? sFactionTemplateStore.LookupEntry(faction) : nullptr;
        return !f || !own || f->IsHostileTo(own);
    };
    auto ground = [&](float x, float y, float z_hint)
    {
        float const gz = bot->GetMap()->GetHeight(bot->GetPhaseShift(), x, y, z_hint + 30.f, true, 100.f);
        return gz > INVALID_HEIGHT ? gz : z_hint;
    };

    // ---- A roaming elite too strong for the bot, close by: step out of its way ----
    if (free_bot && bot->IsAlive() && !bot->IsInCombat())
    {
        LiveWanderer const* near = nullptr;
        float near_d = 0.f;
        for (LiveWanderer const& w : live->wanderers)
        {
            if (w.map != map_id || level >= w.safe_level || std::fabs(w.z - bz) > 30.f || !hostile(w.faction))
                continue;
            float const d = std::hypot(bx - w.x, by - w.y);
            if (d <= w.radius && (!near || d < near_d))
            {
                near = &w;
                near_d = d;
            }
        }
        if (near)
        {
            float ux = 1.f, uy = 0.f;
            if (near_d > 0.5f)
            {
                ux = (bx - near->x) / near_d;
                uy = (by - near->y) / near_d;
            }
            out.dodge = true;
            out.dodge_entry = near->entry;
            out.dx = near->x + ux * (near->radius + 15.f);
            out.dy = near->y + uy * (near->radius + 15.f);
            out.dz = ground(out.dx, out.dy, bz);
        }
    }

    if (t->groups.empty())
        return;
    auto find_live = [&](ObjectGuid::LowType spawn) -> LiveGroup const*
    {
        for (LiveGroup const& l : live->groups)
            if (l.spawn == spawn)
                return &l;
        return nullptr;
    };
    auto find_row = [&](uint32 id) -> Row const*
    {
        for (Row const& r : t->groups)
            if (r.id == id)
                return &r;
        return nullptr;
    };
    auto fill = [&](BotVisit const& bv, LiveGroup const& l, float radius)
    {
        out.valid = true;
        out.arrived = bv.linger_until != 0;
        out.pull = l.pull;
        out.engaged = l.engaged;
        out.entry = bv.entry;
        out.map = l.map;
        out.x = bv.wx;
        out.y = bv.wy;
        out.z = bv.wz;
        out.radius = radius;
        out.elite = l.guid;
        out.ex = l.x;
        out.ey = l.y;
        out.ez = l.z;
        // The roaming elite it came for (Hogger walks his camp), or any while it waits there at its level: it does not run from it (the
        // wait would walk it straight back).
        if (out.dodge && (out.dodge_entry == bv.entry || out.arrived))
            out.dodge = false;
    };

    std::lock_guard<std::mutex> lock(g_bots_mtx);
    auto it = g_bots.find(low);
    if (it == g_bots.end())
    {
        if (!free_bot || live->groups.empty())
            return;
        it = g_bots.emplace(low, BotVisit{}).first;
    }
    BotVisit& bv = it->second;
    bv.seen_ms = now;
    bv.ready = false;
    auto const mt = ai->manual_travel();
    bool const ours = bv.row && mt.set && std::fabs(mt.x - bv.wx) < 1.f && std::fabs(mt.y - bv.wy) < 1.f;

    // ---- A wait under way ----
    if (bv.row)
    {
        LiveGroup const* l = find_live(bv.spawn);
        Row const* r = find_row(bv.row);
        bool end = !l || !r || !free_bot || map_id != l->map || !bot->IsAlive();   // a dead waiter goes back to its own life
        if (!end && !bv.linger_until && !Before(now, bv.travel_until))
            end = true;   // never got there
        if (!end && bv.linger_until && !Before(now, bv.linger_until) && !bot->IsInCombat())
            end = true;   // waited its while
        if (!end && mt.set && !ours)
            end = true;   // another goal took over
        if (end)
        {
            bv.done_until[bv.row] = now + kDoneMs;
            TC_LOG_INFO("playerbot.v2", "[outdoor_elite] {} stops waiting by elite {} ({}).", bot->GetName(), bv.entry,
                        !l ? "it is dead or gone" : bv.linger_until ? "waited its while" : "did not get there");
            if (ours)
                ai->clear_manual_travel();
            bv.row = 0;
            bv.linger_until = 0;
            return;
        }
        // It walked off (a patrol): the waiting place follows it.
        if (std::hypot(l->x - bv.wx, l->y - bv.wy) > r->radius * 2.f + 20.f && !bot->IsInCombat())
        {
            float const d = std::max(1.f, std::hypot(bx - l->x, by - l->y));
            bv.wx = l->x + (bx - l->x) / d * r->radius;
            bv.wy = l->y + (by - l->y) / d * r->radius;
            bv.wz = ground(bv.wx, bv.wy, l->z);
            if (ours)
                ai->set_manual_travel(l->map, bv.wx, bv.wy, bv.wz);
        }
        // There within 50 y: the builder lets the travel goal go at 50 y, idle:outdoor_elite_wait walks the rest.
        if (!bv.linger_until && std::hypot(bx - bv.wx, by - bv.wy) <= 50.f && std::fabs(bz - bv.wz) < 30.f)
        {
            bv.linger_until = now + r->linger_ms;
            if (ours)
                ai->clear_manual_travel();
        }
        bv.ready = bv.linger_until && !bot->IsInCombat() && bot->GetHealthPct() >= 70.f
                && (bot->GetMaxPower(POWER_MANA) <= 0 || bot->GetPower(POWER_MANA) * 2 >= bot->GetMaxPower(POWER_MANA));
        fill(bv, *l, 12.f);
        return;
    }

    // ---- A new wait: a living group elite near enough, a row for the bot's level, rolled once in 6 hours ----
    if (!free_bot || bot->IsInCombat() || !bot->IsAlive() || mt.set || snap.world_event.valid || snap.pvp_zone.hot_valid
        || snap.world_boss.valid || out.dodge)
        return;
    for (Row const& r : t->groups)
    {
        if (level < r.level_min || level > r.level_max)
            continue;
        if (auto dn = bv.done_until.find(r.id); dn != bv.done_until.end())
        {
            if (Before(now, dn->second))
                continue;
            bv.done_until.erase(dn);
        }
        // Its nearest living spawn on the bot's map, in reach.
        LiveGroup const* best = nullptr;
        float best_d = 0.f;
        for (LiveGroup const& l : live->groups)
        {
            if (l.row != r.id || l.map != map_id || l.pull || l.engaged || l.held || !may_fight(l.faction))
                continue;
            float const d = std::hypot(bx - l.x, by - l.y);
            if (d > float(r.value ? r.value : 600) || d < r.radius)
                continue;
            // Inside an elite camp the bot is under the level for (Vile Priestess Hexx in Jintha'Alor): not alone.
            if (DeathHotspots::Instance().Dangerous(l.map, l.x, l.y, level, uint64(GameTime::GetGameTime())))
                continue;
            if (!best || d < best_d)
            {
                best = &l;
                best_d = d;
            }
        }
        if (!best)
            continue;
        // A group and one more at most: the rest stay away.
        uint32 coming = 0;
        for (auto const& [other, ov] : g_bots)
            if (ov.row && ov.spawn == best->spawn && Before(now, ov.seen_ms + kSeenMs))
                ++coming;
        if (coming >= r.size + 1)
            continue;
        if (Roll(low, r.id) >= r.share)
        {
            bv.done_until[r.id] = now + kDoneMs;   // not this bot, this time
            continue;
        }
        // The waiting place: `radius` yards from it, on the bot's side (outside its reach).
        float const ux = (bx - best->x) / best_d, uy = (by - best->y) / best_d;
        bv.row = r.id;
        bv.entry = r.entry;
        bv.spawn = best->spawn;
        bv.wx = best->x + ux * r.radius;
        bv.wy = best->y + uy * r.radius;
        bv.wz = ground(bv.wx, bv.wy, best->z);
        bv.travel_until = now + 15u * 60u * 1000u;
        bv.linger_until = 0;
        ai->set_manual_travel(best->map, bv.wx, bv.wy, bv.wz);
        TC_LOG_INFO("playerbot.v2", "[outdoor_elite] {} lvl={} goes to wait by elite {} ({:.0f} y away).", bot->GetName(), uint32(level),
                    r.entry, best_d);
        fill(bv, *best, 12.f);
        return;
    }
}

} // namespace Playerbot::OutdoorEliteTactics
