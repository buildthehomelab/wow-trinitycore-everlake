// FishingTactics - see FishingTactics.h.

#include "Bot/World/FishingTactics.h"
#include "Api/PlayerbotAPI.h"
#include "Bot/BotAI.h"
#include "Bot/BotRegistry.h"
#include "Bot/BotSnapshot.h"
#include "Bot/DeathHotspots.h"
#include "Bot/Gear/BotGearGenerator.h"
#include "Services.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Item.h"
#include "Log.h"
#include "Loot.h"
#include "Map.h"
#include "MapDefines.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringFormat.h"
#include "WorldSession.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace Playerbot::FishingTactics {

namespace {

constexpr uint32 kFishing         = 131474;   // "Fishing": casts one of the two below (scripts/Spells/spell_generic.cpp)
constexpr uint32 kFishingWithPole = 131490;
constexpr uint32 kDoneMs          = 6u * 3600u * 1000u;
constexpr uint32 kRetryMs         = 20u * 60u * 1000u;   // no place found, or it did not get there
constexpr uint32 kSeenMs          = 15000;
constexpr uint32 kTravelMs        = 8u * 60u * 1000u;
constexpr uint32 kWalkMs          = 90u * 1000u;         // the last 50 yards
constexpr uint32 kPoolCap         = 2;                   // bots at one pool
constexpr uint32 kShoreCap        = 3;                   // bots at one stretch of plain water
constexpr float  kPoolReach       = 20.f;                // the core looks for a pool this far from the bobber (and a little more)
constexpr uint32 kMinFreeSlots    = 3;
constexpr uint32 kMaxMisses       = 5;                   // casts in a row that did not start

struct Row
{
    uint32 id = 0, zone = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 350.f;
    uint32 share = 0;
    uint8  level_min = 1, level_max = 255;
    uint32 linger_ms = 15u * 60u * 1000u;
    uint32 value = 0;
};
struct Place
{
    uint64 spawn = 0;        // the pool's spawn, or the row of a shore (never 0)
    bool   pool = false;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 60.f;
};
struct Table
{
    std::unordered_map<uint32, Row> zones;                      // zone -> row
    std::unordered_map<uint32, std::vector<Place>> places;      // map -> pools and shores
    std::size_t rows = 0, pools = 0, shores = 0;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();
std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}

bool Before(uint32 now, uint32 until) { return int32(until - now) > 0; }

uint32 Roll(uint64 bot_low, uint32 salt)
{
    uint64 h = bot_low * 0x9E3779B97F4A7C15ull ^ (uint64(salt) << 22) ^ uint64(GameTime::GetGameTime() / (6 * 3600)) ^ 0x46495348ull;
    h ^= h >> 30;
    h *= 0xBF58476D1CE4E5B9ull;
    h ^= h >> 27;
    return uint32(h % 100);
}

enum class Phase : uint8 { None, Wanted, Travel, Fishing, Stopping };

struct BotVisit
{
    Phase  phase = Phase::None;
    Row    row;                       // the zone row it fishes by
    uint32 seen_ms = 0;
    uint32 goal_set = 0;              // BuildState has sent it there (1; 2 once there): back to 0 when it took the goal away
    uint32 travel_until = 0, walk_until = 0, linger_until = 0;
    bool   arrived = false;
    char const* end = nullptr;        // Stopping: why
    // The place.
    uint64 spawn = 0;
    bool   pool = false;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, facing = 0.f;
    // The fishing.
    ObjectGuid pole, weapon, offhand;
    bool   pole_out = false;
    uint32 next_ms = 0, misses = 0, casts = 0, catches = 0;
    uint32 restore_until = 0;
    std::unordered_map<uint32, uint32> done_until;   // zone -> ms
};
std::mutex                            g_bots_mtx;   // the snapshot builds may run on the build pool
std::unordered_map<uint64, BotVisit>  g_bots;
// Tick's own memory (world thread only).
std::unordered_map<uint64, uint32>    g_no_stand;   // place -> ms: no stand found there before then
bool                                  g_may_pick = false;   // one search a tick: it asks the terrain a lot
constexpr uint32 kNoStandMs = 3600u * 1000u;
constexpr uint32 kMaxProbes = 600;                  // water probes of one search

bool IsFree(Player const* p)
{
    return !p->GetGroup() && !p->GetMap()->Instanceable() && !p->InBattleground() && !p->IsInFlight() && !p->GetTransport();
}

// ---- The spell ----
SpellEffectInfo const* FishingEffect(SpellInfo const* info)
{
    if (info)
        for (SpellEffectInfo const& e : info->GetEffects())
            if (e.IsEffect(SPELL_EFFECT_TRANS_DOOR) &&
                (e.TargetA.GetTarget() == TARGET_DEST_CASTER_FISHING || e.TargetB.GetTarget() == TARGET_DEST_CASTER_FISHING))
                return &e;
    return nullptr;
}

// The spell the bot casts and the one whose range the bobber lands in.
std::pair<uint32, SpellInfo const*> FishingSpell(Player const* p)
{
    SpellInfo const* with_pole = sSpellMgr->GetSpellInfo(kFishingWithPole, DIFFICULTY_NONE);
    if (!FishingEffect(with_pole))
        with_pole = nullptr;
    if (with_pole && p->HasSpell(kFishing))
        return { kFishing, with_pole };
    SpellInfo const* best = nullptr;
    for (auto const& [id, sp] : p->GetSpellMap())
        if (sp.state != PLAYERSPELL_REMOVED && sp.active && !sp.disabled)
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(id, DIFFICULTY_NONE); FishingEffect(info) && (!best || info->Id > best->Id))
                best = info;
    if (best)
        return { best->Id, best };
    return { with_pole ? kFishingWithPole : 0, with_pole };
}

// ---- The water's edge ----
// Water the core lets a bobber land in (Spell.cpp TARGET_DEST_CASTER_FISHING), with a little to spare.
bool Fishable(Map* map, PhaseShift const& ps, float x, float y, float z, float* level = nullptr)
{
    LiquidData ld;
    if (!map->GetLiquidStatus(ps, x, y, z, {}, &ld))
        return false;
    if (!ld.type_flags.HasFlag(map_liquidHeaderTypeFlags::Water) && !ld.type_flags.HasFlag(map_liquidHeaderTypeFlags::Ocean))
        return false;
    float const ground = map->GetHeight(ps, x, y, z + 2.f, true, 100.f);
    if (ld.level <= ground + 1.f)
        return false;
    if (level)
        *level = ld.level;
    return true;
}

// Every point the cast may land on from (x, y, z) facing `ang` is fishable and, for a pool, in reach of it.
bool CastFits(Map* map, PhaseShift const& ps, float x, float y, float z, float ang, float lo, float hi, Place const* pool, uint32& probes)
{
    for (float const off : { 0.f, -0.3f, 0.3f })
        for (float const d : { (lo + hi) * 0.5f, lo, hi })
        {
            if (++probes > kMaxProbes)
                return false;
            float const cx = x + std::cos(ang + off) * d, cy = y + std::sin(ang + off) * d;
            float level = 0.f;
            if (!Fishable(map, ps, cx, cy, z, &level) || std::fabs(level - z) > 8.f)
                return false;
            if (pool && std::hypot(cx - pool->x, cy - pool->y) > kPoolReach)
                return false;
        }
    return true;
}

bool DryStand(Map* map, PhaseShift const& ps, float x, float y, float z_hint, float& z)
{
    z = map->GetHeight(ps, x, y, z_hint + 8.f, true, 30.f);
    if (z <= INVALID_HEIGHT || std::fabs(z - z_hint) > 12.f)
        return false;
    LiquidData ld;
    return !map->GetLiquidStatus(ps, x, y, z, {}, &ld) || ld.level <= z - 0.05f;
}

// A stand for a place: dry ground at the water's edge, the nearest to the bot.
bool FindStand(Player* p, Place const& pl, float lo, float hi, std::vector<Position> const& taken, float& ox, float& oy, float& oz, float& oa)
{
    Map* map = p->GetMap();
    PhaseShift const& ps = p->GetPhaseShift();
    uint32 probes = 0;
    struct Cand { float x, y, d; };
    std::vector<Cand> cands;
    float const far_r = pl.pool ? std::min(34.f, hi + kPoolReach) : pl.radius;
    for (float r = pl.pool ? 4.f : 0.f; r <= far_r; r += pl.pool ? 4.f : 10.f)
        for (uint32 i = 0; i < (r < 1.f ? 1u : 16u); ++i)
        {
            float const a = float(i) * float(M_PI) / 8.f;
            float const x = pl.x + std::cos(a) * r, y = pl.y + std::sin(a) * r;
            cands.push_back({ x, y, std::hypot(x - p->GetPositionX(), y - p->GetPositionY()) });
        }
    std::ranges::sort(cands, {}, &Cand::d);
    for (Cand const& c : cands)
    {
        if (probes > kMaxProbes)
            return false;
        float z;
        if (!DryStand(map, ps, c.x, c.y, pl.z, z))
            continue;
        if (std::ranges::any_of(taken, [&](Position const& t) { return std::hypot(t.GetPositionX() - c.x, t.GetPositionY() - c.y) < 5.f; }))
            continue;
        if (pl.pool)
        {
            float const a = std::atan2(pl.y - c.y, pl.x - c.x);
            if (!CastFits(map, ps, c.x, c.y, z, a, lo, hi, &pl, probes))
                continue;
            ox = c.x; oy = c.y; oz = z; oa = a;
            return true;
        }
        for (uint32 i = 0; i < 8; ++i)
        {
            float const a = float(i) * float(M_PI) / 4.f;
            if (!CastFits(map, ps, c.x, c.y, z, a, lo, hi, nullptr, probes))
                continue;
            ox = c.x; oy = c.y; oz = z; oa = Position::NormalizeOrientation(a);
            return true;
        }
    }
    return false;
}

// ---- Skill ----
bool SkillFits(Player const* p, uint32 area_id, uint32 margin)
{
    AreaTableEntry const* area = sAreaTableStore.LookupEntry(area_id);
    if (!area)
        return false;
    ContentTuningEntry const* ct = DB2Manager::GetContentTuningForArea(area);
    int32 const skill = p->GetSkillValue(p->GetProfessionSkillForExp(SKILL_FISHING, ct ? ct->ExpansionID : 0));
    return skill > 0 && skill >= sObjectMgr->GetFishingBaseSkillLevel(area) + int32(margin);
}

GameObject* LivePool(Map* map, uint64 spawn)
{
    auto bounds = map->GetGameObjectBySpawnIdStore().equal_range(spawn);
    for (auto it = bounds.first; it != bounds.second; ++it)
        if (it->second->IsInWorld() && it->second->isSpawned())
            return it->second;
    return nullptr;
}

bool RealPlayerNear(GameObject const* go, float range)
{
    std::list<Player*> near;
    go->GetPlayerListInGrid(near, range);
    return std::ranges::any_of(near, [](Player* p) { return p && p->IsAlive() && !Services::Registry().has(BotId(p->GetGUID().GetCounter())); });
}

// Choose a place for the bot (g_bots_mtx held). The nearest pool that is up, else plain water.
bool Pick(Player* p, uint64 low, BotVisit& bv, Table const& t, uint32 now, float reach, bool pools_only)
{
    auto mp = t.places.find(p->GetMapId());
    if (mp == t.places.end())
        return false;
    auto const [spell, info] = FishingSpell(p);
    if (!spell || !info)
        return false;
    // The bobber lands the spell's range from the bot plus its reach (WorldObject::GetClosePoint).
    auto const [rlo, rhi] = info->GetMinMaxRange(true);
    float const reach_add = DEFAULT_PLAYER_BOUNDING_RADIUS + p->GetCombatReach();
    float const lo = rlo + reach_add, hi = rhi + reach_add;
    g_may_pick = false;
    struct Cand { Place pl; float d; };
    std::vector<Cand> cands;
    for (Place const& pl : mp->second)
    {
        float const d = std::hypot(pl.x - p->GetPositionX(), pl.y - p->GetPositionY());
        if (auto ns = g_no_stand.find(pl.spawn); ns != g_no_stand.end() && Before(now, ns->second))
            continue;
        if (d > reach || std::fabs(pl.z - p->GetPositionZ()) > 80.f)
            continue;
        Cand c{ pl, d };
        if (c.pl.pool)
        {
            GameObject* go = LivePool(p->GetMap(), pl.spawn);
            if (!go || RealPlayerNear(go, 30.f))
            {
                if (pools_only || go)
                    continue;
                c.pl.pool = false;      // not up: plain water by it
                c.pl.radius = 40.f;
            }
        }
        else if (pools_only)
            continue;
        cands.push_back(c);
    }
    std::ranges::sort(cands, [](Cand const& a, Cand const& b) { return a.pl.pool != b.pl.pool ? a.pl.pool : a.d < b.d; });
    uint32 tried = 0;
    for (Cand const& c : cands)
    {
        std::vector<Position> taken;
        uint32 here = 0;
        for (auto const& [other, ov] : g_bots)
            if (other != low && (ov.phase == Phase::Travel || ov.phase == Phase::Fishing) && ov.map == p->GetMapId() && Before(now, ov.seen_ms + kSeenMs))
            {
                if (ov.spawn == c.pl.spawn)
                    ++here;
                if (std::hypot(ov.x - c.pl.x, ov.y - c.pl.y) < 80.f)
                    taken.emplace_back(ov.x, ov.y, ov.z);
            }
        if (here >= (c.pl.pool ? kPoolCap : kShoreCap))
            continue;
        if (!SkillFits(p, p->GetMap()->GetAreaId(p->GetPhaseShift(), c.pl.x, c.pl.y, c.pl.z), bv.row.value))
            continue;
        if (++tried > 2)
            return false;
        float x, y, z, a;
        if (!FindStand(p, c.pl, lo, hi, taken, x, y, z, a))
        {
            if (taken.empty())
                g_no_stand[c.pl.spawn] = now + kNoStandMs;
            continue;
        }
        if (DeathHotspots::Instance().Dangerous(p->GetMapId(), x, y, p->GetLevel(), uint64(GameTime::GetGameTime())))
            continue;
        bv.spawn = c.pl.spawn;
        bv.pool = c.pl.pool;
        bv.map = p->GetMapId();
        bv.x = x; bv.y = y; bv.z = z; bv.facing = a;
        bv.arrived = false;
        bv.goal_set = 0;
        bv.travel_until = now + kTravelMs;
        bv.walk_until = 0;
        bv.misses = 0;
        bv.phase = Phase::Travel;
        TC_LOG_INFO("playerbot.v2", "[fishing] {} lvl={} goes fishing at {} {} in zone {} ({:.0f} y away).", p->GetName(), uint32(p->GetLevel()),
                    c.pl.pool ? "pool" : "shore", c.pl.spawn, bv.row.zone, c.d);
        return true;
    }
    return false;
}

// ---- The pole ----
uint16 MainPos() { return (uint16(INVENTORY_SLOT_BAG_0) << 8) | EQUIPMENT_SLOT_MAINHAND; }
uint16 OffPos()  { return (uint16(INVENTORY_SLOT_BAG_0) << 8) | EQUIPMENT_SLOT_OFFHAND; }

Item* BagPole(Player* p)
{
    Item* pole = nullptr;
    p->ForEachItem(ItemSearchLocation::Default, [&](Item* it)
    {
        if (!V2::Gear::IsFishingPole(it->GetEntry()) || it->IsBroken())
            return ItemSearchCallbackResult::Continue;
        pole = it;
        return ItemSearchCallbackResult::Stop;
    });
    return pole;
}

bool TakePole(Player* p, BotVisit& bv)
{
    Item* main = p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    if (main && V2::Gear::IsFishingPole(main->GetEntry()))
    {
        if (!bv.pole_out)
            bv.pole = main->GetGUID();
        bv.pole_out = true;
        return true;
    }
    Item* pole = BagPole(p);
    if (!pole)
        return false;
    Item* off = p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
    if (!bv.pole_out)   // else something swapped it out: its own kit is already noted
    {
        bv.weapon = main ? main->GetGUID() : ObjectGuid::Empty;
        bv.offhand = off ? off->GetGUID() : ObjectGuid::Empty;
    }
    bv.pole = pole->GetGUID();
    if (API(p).equip_item(pole->GetBagSlot(), pole->GetSlot(), EQUIPMENT_SLOT_MAINHAND) != Result::Ok)
        return false;
    bv.pole_out = p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND) == pole;
    return bv.pole_out;
}

// Its own weapon (and off hand) back. True once nothing more is to do.
bool PutPoleAway(Player* p, BotVisit& bv)
{
    if (!bv.pole_out)
        return true;
    if (!p->IsAlive())
        return false;
    Item* main = p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    if (main && main->GetGUID() == bv.pole)
    {
        if (Item* w = bv.weapon.IsEmpty() ? nullptr : p->GetItemByGuid(bv.weapon))
            p->SwapItem(w->GetPos(), MainPos());
        else
        {
            ItemPosCountVec dest;
            if (p->CanStoreItem(NULL_BAG, NULL_SLOT, dest, main, false) == EQUIP_ERR_OK)
            {
                p->RemoveItem(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND, true);
                p->StoreItem(dest, main, true);
            }
        }
        main = p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
        if (main && main->GetGUID() == bv.pole)
            return false;
    }
    if (!bv.offhand.IsEmpty() && !p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND))
        if (Item* o = p->GetItemByGuid(bv.offhand))
        {
            p->SwapItem(o->GetPos(), OffPos());
            if (!p->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND))
                return false;
        }
    bv.pole_out = false;
    return true;
}

void InterruptFishing(Player* p)
{
    if (Spell const* s = p->GetCurrentSpell(CURRENT_CHANNELED_SPELL); s && FishingEffect(s->GetSpellInfo()))
        p->InterruptSpell(CURRENT_CHANNELED_SPELL);
}

// Take what the bobber (or the pool) gave: the open loot windows of a bobber or a pool.
bool TakeCatch(Player* p)
{
    p->PruneDeadLootViews();
    std::vector<Loot*> loots;
    for (auto const& [guid, loot] : p->GetAELootView())
        if (loot && loot->GetOwnerGUID().IsGameObject())
            if (GameObject const* go = p->GetMap()->GetGameObject(loot->GetOwnerGUID());
                go && (go->GetGoType() == GAMEOBJECT_TYPE_FISHINGNODE || go->GetGoType() == GAMEOBJECT_TYPE_FISHINGHOLE))
                loots.push_back(loot);
    for (Loot* loot : loots)
    {
        ObjectGuid const owner = loot->GetOwnerGUID();
        for (uint32 slot = 0; slot < loot->items.size(); ++slot)
        {
            NotNormalLootItem* ffa = nullptr;
            LootItem* it = loot->LootItemInSlot(slot, p, &ffa);
            if (!it || it->is_looted || it->is_blocked || (ffa && ffa->is_looted))
                continue;
            p->StoreLootItem(owner, uint8(slot), loot);
        }
        p->GetSession()->DoLootRelease(loot);
    }
    return !loots.empty();
}

void Stop(Player* p, BotVisit& bv, uint32 now, char const* why, uint32 rest_ms)
{
    TC_LOG_INFO("playerbot.v2", "[fishing] {} stops fishing in zone {}: {} ({} casts, {} catches).", p ? p->GetName() : "?", bv.row.zone, why,
                bv.casts, bv.catches);
    bv.done_until[bv.row.zone] = now + rest_ms;
    bv.phase = Phase::Stopping;
    bv.end = why;
    bv.restore_until = now + 3u * 60u * 1000u;
    bv.casts = bv.catches = 0;
    if (p)
        InterruptFishing(p);
}

// One bot at the water. World thread.
void Fish(Player* p, uint64 low, BotVisit& bv, Table const& t, uint32 now)
{
    if (!Before(now, bv.linger_until))
        return Stop(p, bv, now, "fished its while", kDoneMs);
    if (p->GetFreeInventorySlotCount() < kMinFreeSlots - 1)
        return Stop(p, bv, now, "bags full", kDoneMs);
    if (bv.pool)
    {
        GameObject* go = LivePool(p->GetMap(), bv.spawn);
        bool const waiting = p->GetCurrentSpell(CURRENT_CHANNELED_SPELL) != nullptr;
        if (!waiting && !g_may_pick && (!go || RealPlayerNear(go, 25.f)))
            return;   // next second
        if (!waiting && (!go || RealPlayerNear(go, 25.f)))
        {
            // Fished out, or a player came for it: the next one, else it goes on its way.
            if (!Pick(p, low, bv, t, now, 150.f, /*pools_only*/ true))
                Stop(p, bv, now, go ? "left the pool to a player" : "the pool is empty", kRetryMs);
            return;
        }
    }
    if (Spell const* ch = p->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
    {
        if (!FishingEffect(ch->GetSpellInfo()))
            return;
        bv.misses = 0;
        for (ObjectGuid const& g : p->m_unitData->ChannelObjects)
        {
            GameObject* bob = g.IsGameObject() ? p->GetMap()->GetGameObject(g) : nullptr;
            if (!bob || bob->GetGoType() != GAMEOBJECT_TYPE_FISHINGNODE || bob->getLootState() != GO_READY)
                continue;
            bob->Use(p);
            if (TakeCatch(p))
                ++bv.catches;
            bv.next_ms = now + urand(1000, 3500);
            break;
        }
        return;
    }
    if (Before(now, bv.next_ms) || p->IsNonMeleeSpellCast(false))
        return;
    if (!p->IsStandState())
    {
        if (p->HasAuraType(SPELL_AURA_MOD_REGEN) || p->HasAuraType(SPELL_AURA_MOD_POWER_REGEN) || p->HasAuraType(SPELL_AURA_OBS_MOD_HEALTH))
            return;   // a meal or a drink first
        p->SetStandState(UNIT_STAND_STATE_STAND);
    }
    if (p->IsMounted())
        p->RemoveAurasByType(SPELL_AURA_MOUNTED);
    if (std::hypot(p->GetPositionX() - bv.x, p->GetPositionY() - bv.y) > kStandReach)
    {
        // idle:fishing walks it back to its place.
        bv.next_ms = now + 2000;
        if (++bv.misses > kMaxMisses * 3)
            Stop(p, bv, now, "kept away from its place", kRetryMs);
        return;
    }
    if (p->isMoving())
    {
        API(p).stop_movement(/*clear_generators*/ true);
        bv.next_ms = now + 1000;
        if (++bv.misses > kMaxMisses)
            Stop(p, bv, now, "could not stand still", kRetryMs);
        return;
    }
    if (!TakePole(p, bv))
        return Stop(p, bv, now, "cannot take its fishing pole in hand", kRetryMs);
    auto const [spell, info] = FishingSpell(p);
    if (!spell || !info)
        return Stop(p, bv, now, "knows no Fishing", kDoneMs);
    p->SetFacingTo(bv.facing);
    p->SetOrientation(bv.facing);
    ++bv.casts;
    p->CastSpell(p, spell, false);
    bv.next_ms = now + 2500;
    // Counts until a channel is seen: a cast the core refuses (too shallow, not here) starts none.
    if (++bv.misses > kMaxMisses)
        Stop(p, bv, now, "the cast does not start", kDoneMs);
}

} // namespace

void Load()
{
    auto t = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    std::unordered_map<uint32, std::vector<Row>> by_creature;
    std::vector<std::pair<std::string, Row>> by_title;
    auto open_map = [](uint32 map)
    {
        MapEntry const* me = sMapStore.LookupEntry(map);
        return me && !me->Instanceable();
    };
    uint64 shore_id = 0;
    auto add_shore = [&](Row const& r, uint32 map, float x, float y, float z)
    {
        // A shore's id: above any spawn id.
        t->places[map].push_back(Place{ (uint64(1) << 48) + ++shore_id, false, map, x, y, z, r.radius });
        ++t->shores;
    };
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT id, zone, kind, map, x, y, z, radius, share, level_min, level_max, linger_min, value, note "
            "FROM `{}`.playerbot_v2_fishing_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            Row r;
            r.id = f[0].GetUInt32();
            r.zone = f[1].GetUInt32();
            std::string const kind = f[2].GetString();
            r.map = f[3].GetUInt32();
            r.x = f[4].GetFloat();
            r.y = f[5].GetFloat();
            r.z = f[6].GetFloat();
            r.radius = std::clamp(f[7].GetFloat(), 5.f, 1000.f);
            r.share = std::min<uint32>(f[8].GetUInt32(), 100);
            r.level_min = uint8(std::min<uint32>(f[9].GetUInt32(), 255));
            r.level_max = uint8(std::min<uint32>(f[10].GetUInt32(), 255));
            r.linger_ms = std::clamp<uint32>(f[11].GetUInt32(), 1, 24 * 60) * 60u * 1000u;
            r.value = f[12].GetUInt32();
            std::string const note = f[13].GetString();
            if (kind == "zone" && r.zone)
                t->zones[r.zone] = r;
            else if (kind == "shore")
            {
                r.radius = std::min(r.radius, 100.f);
                if (!note.empty())
                    by_title.emplace_back(note, r);
                else if (r.value)
                    by_creature[r.value].push_back(r);
                else if (open_map(r.map))
                    add_shore(r, r.map, r.x, r.y, r.z);
            }
            else
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] fishing tactic {}: kind '{}' is not understood, row skipped.", r.id, kind);
                continue;
            }
            ++t->rows;
        } while (res->NextRow());
    }
    // The creatures of a title ("Fishing Trainer"): every template that carries it.
    if (!by_title.empty())
        for (auto const& [entry, ct] : sObjectMgr->GetCreatureTemplates())
            for (auto const& [title, r] : by_title)
                if (ct.SubName == title)
                    by_creature[entry].push_back(r);
    if (!t->zones.empty())
    {
        if (!by_creature.empty())
            for (auto const& [id, data] : sObjectMgr->GetAllCreatureData())
                if (auto it = by_creature.find(data.id); it != by_creature.end() && open_map(data.mapId))
                    for (Row const& r : it->second)
                        add_shore(r, data.mapId, data.spawnPoint.GetPositionX(), data.spawnPoint.GetPositionY(), data.spawnPoint.GetPositionZ());
        for (auto const& [id, data] : sObjectMgr->GetAllGameObjectData())
        {
            GameObjectTemplate const* gt = sObjectMgr->GetGameObjectTemplate(data.id);
            if (!gt || gt->type != GAMEOBJECT_TYPE_FISHINGHOLE || !open_map(data.mapId))
                continue;
            t->places[data.mapId].push_back(Place{ uint64(id), true, uint32(data.mapId), data.spawnPoint.GetPositionX(),
                                                   data.spawnPoint.GetPositionY(), data.spawnPoint.GetPositionZ(), 40.f });
            ++t->pools;
        }
    }
    std::size_t const n = t->rows, np = t->pools, ns = t->shores, nz = t->zones.size();
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(t);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} fishing tactic row(s) for the bots ({} zones, {} shores; {} pool spawns in the "
                "world).", n, nz, ns, np);
}

std::size_t Count()
{
    return Current()->rows;
}

bool HoldsPole(uint64 bot_low)
{
    std::lock_guard<std::mutex> lock(g_bots_mtx);
    auto it = g_bots.find(bot_low);
    return it != g_bots.end() && it->second.pole_out;
}

void Tick(uint32 now)
{
    auto t = Current();
    std::lock_guard<std::mutex> lock(g_bots_mtx);
    g_may_pick = true;
    for (auto& [low, bv] : g_bots)
    {
        if (bv.phase == Phase::None)
            continue;
        Player* p = ObjectAccessor::FindPlayer(ObjectGuid::Create<HighGuid::Player>(low));
        if (!p || !p->IsInWorld())
        {
            // Between maps: it comes back. Logged out: a pole left in hand is replaced by the gear rules at the next login.
            if (!Before(now, bv.seen_ms + kSeenMs))
            {
                bv.phase = Phase::None;
                bv.pole_out = false;
                bv.goal_set = 0;
            }
            continue;
        }
        if (!Before(now, bv.seen_ms + kSeenMs) && bv.phase == Phase::Wanted)
        {
            bv.phase = Phase::None;
            continue;
        }
        switch (bv.phase)
        {
            case Phase::Wanted:
                if (!g_may_pick)
                    break;
                if (!IsFree(p) || p->IsInCombat() || !p->IsAlive())
                {
                    bv.phase = Phase::None;
                    break;
                }
                if (p->GetFreeInventorySlotCount() < kMinFreeSlots || !BagPole(p) || !Pick(p, low, bv, *t, now, bv.row.radius, false))
                {
                    bv.done_until[bv.row.zone] = now + kRetryMs;
                    bv.phase = Phase::None;
                    break;
                }
                bv.linger_until = 0;
                break;
            case Phase::Travel:
            case Phase::Fishing:
                if (!IsFree(p) || !p->IsAlive() || p->GetMapId() != bv.map)
                    Stop(p, bv, now, "it has other things to do", kRetryMs);
                else if (p->IsInCombat())
                {
                    if (bv.phase == Phase::Fishing || bv.pole_out)
                        Stop(p, bv, now, "a fight", kRetryMs);
                }
                else if (bv.phase == Phase::Fishing)
                    Fish(p, low, bv, *t, now);
                else if (bv.arrived)
                {
                    if (std::hypot(p->GetPositionX() - bv.x, p->GetPositionY() - bv.y) <= kStandReach && std::fabs(p->GetPositionZ() - bv.z) < 5.f)
                    {
                        bv.phase = Phase::Fishing;
                        bv.next_ms = now + urand(500, 2500);
                        if (!bv.linger_until)
                            bv.linger_until = now + bv.row.linger_ms;
                    }
                    else if (!Before(now, bv.walk_until))
                        Stop(p, bv, now, "could not reach the water", kRetryMs);
                }
                else if (!Before(now, bv.travel_until))
                    Stop(p, bv, now, "did not get there", kRetryMs);
                break;
            default:
                break;
        }
        if (bv.phase == Phase::Stopping)
        {
            InterruptFishing(p);
            if (!p->IsAlive())
                bv.restore_until = now + 3u * 60u * 1000u;   // after it is up again
            bool const away = PutPoleAway(p, bv);
            // BuildState takes the travel goal away first (goal_set 0).
            if ((away && !bv.goal_set) || (p->IsAlive() && !Before(now, bv.restore_until)))
            {
                bv.pole_out = false;
                bv.goal_set = 0;
                bv.phase = Phase::None;
            }
        }
    }
}

void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap)
{
    FishingTripState& out = snap.fishing_trip;
    out.reset();
    if (!bot || !bot->IsInWorld() || !ai)
        return;
    auto t = Current();
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    bool const free_bot = snap.owner_guid.IsEmpty() && IsFree(bot);
    std::lock_guard<std::mutex> lock(g_bots_mtx);
    auto it = g_bots.find(low);
    auto const mt = ai->manual_travel();

    if (it != g_bots.end() && it->second.phase != Phase::None)
    {
        BotVisit& bv = it->second;
        bv.seen_ms = now;
        out.pole_out = bv.pole_out;
        // Any of the visits comes first (an event, a raid, a boss, an elite).
        bool const visit = snap.world_event.valid || snap.pvp_zone.hot_valid || snap.world_boss.valid || snap.outdoor_elite.valid
                        || snap.outdoor_elite.dodge;
        if (bv.phase == Phase::Wanted)
        {
            if (!free_bot || mt.set || visit)
                bv.phase = Phase::None;
            return;
        }
        bool const ours = bv.goal_set && mt.set && std::fabs(mt.x - bv.x) < 1.f && std::fabs(mt.y - bv.y) < 1.f;
        if (bv.phase == Phase::Stopping)
        {
            if (ours)
                ai->clear_manual_travel();
            bv.goal_set = 0;
            return;
        }
        if (!free_bot || visit || (mt.set && !ours))
        {
            // Another goal took over (or an owner).
            if (ours)
                ai->clear_manual_travel();
            TC_LOG_INFO("playerbot.v2", "[fishing] {} stops fishing in zone {}: another goal.", bot->GetName(), bv.row.zone);
            bv.done_until[bv.row.zone] = now + kRetryMs;
            bv.phase = Phase::Stopping;
            bv.goal_set = 0;
            bv.restore_until = now + 3u * 60u * 1000u;
            bv.casts = bv.catches = 0;
            return;
        }
        float const d = std::hypot(bot->GetPositionX() - bv.x, bot->GetPositionY() - bv.y);
        if (bv.phase == Phase::Travel)
        {
            // There within 50 y: the builder lets the travel goal go at 50 y, idle:fishing walks the rest.
            if (!bv.arrived && d <= 50.f)
            {
                bv.arrived = true;
                bv.walk_until = now + kWalkMs;
                if (ours)
                    ai->clear_manual_travel();
                bv.goal_set = 2;
            }
            else if (!bv.arrived && !bv.goal_set)
            {
                ai->set_manual_travel(bv.map, bv.x, bv.y, bv.z);
                bv.goal_set = 1;
            }
        }
        out.valid = true;
        out.arrived = bv.arrived;
        out.map = bv.map;
        out.x = bv.x;
        out.y = bv.y;
        out.z = bv.z;
        return;
    }

    // ---- A new trip: the zone has a row for the bot, rolled once in 6 hours ----
    if (t->zones.empty() || !free_bot || !bot->IsAlive() || bot->IsInCombat() || mt.set || snap.world_event.valid || snap.pvp_zone.hot_valid
        || snap.world_boss.valid || snap.outdoor_elite.valid || snap.outdoor_elite.dodge)
        return;
    auto zr = t->zones.find(bot->GetZoneId());
    if (zr == t->zones.end())
        return;
    Row const& r = zr->second;
    if (bot->GetLevel() < r.level_min || bot->GetLevel() > r.level_max || !bot->HasSkill(SKILL_FISHING))
        return;
    if (it == g_bots.end())
        it = g_bots.emplace(low, BotVisit{}).first;
    BotVisit& bv = it->second;
    if (auto dn = bv.done_until.find(r.zone); dn != bv.done_until.end())
    {
        if (Before(now, dn->second))
            return;
        bv.done_until.erase(dn);
    }
    if (Roll(low, r.id) >= r.share)
    {
        bv.done_until[r.zone] = now + 3600u * 1000u;   // not this bot, this time
        return;
    }
    bv.row = r;
    bv.seen_ms = now;
    bv.pole_out = false;
    bv.phase = Phase::Wanted;
}

} // namespace Playerbot::FishingTactics
