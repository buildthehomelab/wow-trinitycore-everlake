#include "DungeonScript.h"
#include "../BotSnapshotView.h"
#include "../BotSnapshot.h"
#include "../ClassTables.h"       // IsVanillaRealm
#include "Tactics/DungeonTactics.h"
#include "../Raid/RaidEncounters.h"
#include "DatabaseEnv.h"
#include "Config.h"
#include "Log.h"
#include <algorithm>
#include <mutex>
#include <unordered_map>

namespace Playerbot {

namespace {
inline uint64_t MakeKey(uint32_t map_id, uint32_t difficulty)
{
    return (static_cast<uint64_t>(map_id) << 8) | (difficulty & 0xFFu);
}

// Dungeon route waypoints are STATIC, map-derived nav data (chain-pathfound
// from the navmesh) — identical across every realm running the same maps, just
// like the shared handcrafted_road table. They live in the shared playerbot
// schema (Playerbot.SharedDatabase, default "playerbot") so all servers share
// ONE copy instead of duplicating them in every realm's world DB, and queried
// via CharacterDatabase with a schema qualifier (mirrors BotNamePool /
// WorldMetadata — same MySQL server, cross-schema reference).
// Playerbot.Behavior.DungeonTactics (default on): the generated mob tactics (Tactics/DungeonTactics.h) feed the advice on a Classic realm.
bool DungeonTacticsEnabled()
{
    static bool const on = IsVanillaRealm() && sConfigMgr->GetBoolDefault("Playerbot.Behavior.DungeonTactics", true, true);
    return on;
}

std::string const& SharedDb()
{
    static std::string const db =
        sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    return db;
}
}

void DungeonScriptMgr::Register(std::unique_ptr<DungeonScript> script)
{
    if (!script) return;
    const uint64_t key = MakeKey(script->map_id(), script->difficulty_id());
    // Duplicate-map_id detection. The audit (2026-05-14) caught 3 scripts
    // registered against the wrong map (LostCityOfTolvir 754→755,
    // TempleOfSethraliss 1862→1877, Arcway/Vault sharing 1493). The first
    // registration wins emplace; the second silently no-ops with no error
    // unless we surface it. Log a WARN so the next time someone adds a
    // dungeon they catch the collision immediately at module init.
    if (auto it = scripts_.find(key); it != scripts_.end())
    {
        TC_LOG_WARN("playerbot.v2",
            "[DungeonScriptMgr] duplicate registration: '{}' (map={}, diff={}) "
            "conflicts with already-registered '{}'; new script discarded. "
            "Verify map_id is correct.",
            script->name(), script->map_id(), script->difficulty_id(),
            it->second ? it->second->name() : "<null>");
        return;
    }
    scripts_.emplace(key, std::move(script));
}

void DungeonScriptMgr::RegisterGlobal(std::unique_ptr<DungeonScript> script)
{
    if (!script) return;
    global_scripts_.push_back(std::move(script));
}

DungeonScript const* DungeonScriptMgr::GetScriptFor(uint32_t map_id, uint32_t difficulty_id) const
{
    if (auto it = scripts_.find(MakeKey(map_id, difficulty_id)); it != scripts_.end())
        return it->second.get();
    if (difficulty_id != 0)
    {
        if (auto it = scripts_.find(MakeKey(map_id, 0)); it != scripts_.end())
            return it->second.get();
    }
    return nullptr;
}

namespace {
inline void cat_lists(std::vector<uint32_t>& d, std::vector<uint32_t> const& s)
{
    d.insert(d.end(), s.begin(), s.end());
}

inline void MergeAdvice(DungeonAdvice& dst, DungeonAdvice const& src)
{
    auto cat = [](std::vector<uint32_t>& d, std::vector<uint32_t> const& s)
    { d.insert(d.end(), s.begin(), s.end()); };
    cat(dst.high_priority_kill_entries, src.high_priority_kill_entries);
    cat(dst.mandatory_interrupt_spells, src.mandatory_interrupt_spells);
    cat(dst.cc_priority_entries,        src.cc_priority_entries);
    cat(dst.dangerous_auras,            src.dangerous_auras);
    cat(dst.kite_creature_entries,      src.kite_creature_entries);
    cat(dst.spread_on_self_auras,       src.spread_on_self_auras);
    cat(dst.stack_on_cast_spells,       src.stack_on_cast_spells);
    cat(dst.dispel_priority_spells,     src.dispel_priority_spells);
    cat(dst.pull_separately_entries,        src.pull_separately_entries);
    cat(dst.pull_separately_auras,          src.pull_separately_auras);
    cat(dst.dispel_enemy_priority_spells,   src.dispel_enemy_priority_spells);
    cat(dst.tank_swap_on_spells,        src.tank_swap_on_spells);
    cat(dst.soak_spells,                src.soak_spells);
    cat(dst.bosses,                     src.bosses);
    dst.keep_clear_of_carriers.insert(dst.keep_clear_of_carriers.end(),
        src.keep_clear_of_carriers.begin(), src.keep_clear_of_carriers.end());
    dst.spread_from_bosses.insert(dst.spread_from_bosses.end(),
        src.spread_from_bosses.begin(), src.spread_from_bosses.end());
    dst.progression_waypoints.insert(dst.progression_waypoints.end(),
        src.progression_waypoints.begin(), src.progression_waypoints.end());
}

// ORDER-PRESERVING dedup (audit B29/B35): the old sort+unique re-ordered
// every vector NUMERICALLY each tick, destroying the authored encounter
// progression that bosses[] (and high_priority_kill_entries) explicitly
// encode — tank-advance walks bosses[] in order, so any dungeon whose later
// boss had a lower creature entry got its progression scrambled. Keep first
// occurrence, preserve authored order; vectors are <=32 entries so the
// linear-scan dedup costs no more than the sort did.
inline void DedupAdvice(DungeonAdvice& a)
{
    auto dedup = [](std::vector<uint32_t>& v)
    {
        if (v.size() < 2) return;
        std::vector<uint32_t> out;
        out.reserve(v.size());
        for (uint32_t x : v)
            if (std::find(out.begin(), out.end(), x) == out.end())
                out.push_back(x);
        v.swap(out);
    };
    dedup(a.high_priority_kill_entries);
    dedup(a.mandatory_interrupt_spells);
    dedup(a.cc_priority_entries);
    dedup(a.dangerous_auras);
    dedup(a.kite_creature_entries);
    dedup(a.spread_on_self_auras);
    dedup(a.stack_on_cast_spells);
    dedup(a.dispel_priority_spells);
    dedup(a.pull_separately_entries);
    dedup(a.pull_separately_auras);
    dedup(a.dispel_enemy_priority_spells);
    dedup(a.tank_swap_on_spells);
    dedup(a.soak_spells);
    dedup(a.bosses);
    // Waypoints are positional — duplicates are intentional in scripts
    // that re-walk a corridor (path-and-return patterns). Don't dedup.
}
}

DungeonAdvice DungeonScriptMgr::GetAdvice(BotSnapshotView const& s) const
{
    DungeonAdvice merged;
    if (DungeonScript const* per_dungeon = GetScriptFor(s.map_id(), s.raw().instance_ctx.map_difficulty))
        merged = per_dungeon->get_advice(s);
    for (auto const& gs : global_scripts_)
        MergeAdvice(merged, gs->get_advice(s));
    // What every mob of the dungeon casts and the counters for it, generated from VMaNGOS data. Appended after the hand-written advice, so
    // an entry a script lists keeps its place at the front.
    if (DungeonTacticsEnabled())
        Tactics::AppendAdvice(s.map_id(), merged);
    // The hand-written tactics of the shared DB (LoadPlaceTactics): their kill-first entries lead the kill order, the rest add on.
    {
        std::shared_ptr<PlaceTacticTable const> tactics;
        {
            std::shared_lock<std::shared_mutex> lock(routes_mutex_);
            tactics = place_tactics_;
        }
        if (tactics)
            if (auto it = tactics->find(s.map_id()); it != tactics->end())
            {
                DungeonAdvice const& t = it->second;
                merged.high_priority_kill_entries.insert(merged.high_priority_kill_entries.begin(),
                                                         t.high_priority_kill_entries.begin(), t.high_priority_kill_entries.end());
                // Only the kinds LoadPlaceTactics fills.
                cat_lists(merged.mandatory_interrupt_spells, t.mandatory_interrupt_spells);
                cat_lists(merged.cc_priority_entries, t.cc_priority_entries);
                cat_lists(merged.dangerous_auras, t.dangerous_auras);
                cat_lists(merged.pull_separately_entries, t.pull_separately_entries);
                cat_lists(merged.ignore_entries, t.ignore_entries);
                merged.pull_back_spots.insert(merged.pull_back_spots.end(), t.pull_back_spots.begin(), t.pull_back_spots.end());
            }
    }
    // Per-tick dedup: cleans up 16+ scripts with copy-paste duplicate
    // spell IDs in mandatory_interrupt_spells / 9 with duplicates in
    // dangerous_auras / 3 in high_priority_kill_entries. The consumer
    // rules scan these vectors linearly; the script-side dups never
    // changed correctness (matching the same ID twice is a no-op) but
    // they wasted compares and made the audit log noisier.
    DedupAdvice(merged);
    // Inject the DB route_waypoints (the shared playerbot DB is the single
    // route source — no script authors chains anymore; the empty() guard is
    // kept as a safety valve for any future script override). Copy the
    // shared_ptr under a brief shared_lock so a concurrent hot-reload
    // (`.playerbot reloadroutes`) swapping the table can't invalidate this
    // read; the immutable snapshot stays alive via the local shared_ptr.
    // Difficulty-0 rows are the "any-difficulty" default.
    if (merged.route_waypoints.empty())
    {
        std::shared_ptr<RouteTable const> routes;
        {
            std::shared_lock<std::shared_mutex> lock(routes_mutex_);
            routes = generated_routes_;
        }
        if (routes && !routes->empty())
        {
            const uint32_t diff = s.raw().instance_ctx.map_difficulty;
            auto it = routes->find(MakeKey(s.map_id(), diff));
            if (it == routes->end() && diff != 0)
                it = routes->find(MakeKey(s.map_id(), 0));
            if (it != routes->end())
                merged.route_waypoints = it->second;
        }
    }
    return merged;
}

std::vector<DungeonAdvice::ProgressionPoint> DungeonScriptMgr::RouteFor(uint32_t map_id, uint32_t difficulty) const
{
    std::shared_ptr<RouteTable const> routes;
    {
        std::shared_lock<std::shared_mutex> lock(routes_mutex_);
        routes = generated_routes_;
    }
    if (!routes)
        return {};
    auto it = routes->find(MakeKey(map_id, difficulty));
    if (it == routes->end() && difficulty != 0)
        it = routes->find(MakeKey(map_id, 0));
    return it != routes->end() ? it->second : std::vector<DungeonAdvice::ProgressionPoint>{};
}

size_t DungeonScriptMgr::LoadGeneratedRoutes()
{
    // Hot-reload safe: build the new table completely OFF-lock (the DB query
    // can take milliseconds), then publish it with one brief exclusive swap.
    // Concurrent GetAdvice readers holding the old shared_ptr keep a coherent
    // snapshot until their tick finishes.
    auto fresh = std::make_shared<RouteTable>();
    size_t count = 0;
    QueryResult result = CharacterDatabase.Query(fmt::format(
        "SELECT map_id, difficulty, position_x, position_y, position_z "
        "FROM {}.playerbot_dungeon_routes ORDER BY map_id, difficulty, seq",
        SharedDb()).c_str());
    if (result)
    {
        do
        {
            Field* f = result->Fetch();
            const uint32_t map  = f[0].GetUInt16();
            const uint32_t diff = f[1].GetUInt8();
            (*fresh)[MakeKey(map, diff)].push_back(
                DungeonAdvice::ProgressionPoint{ f[2].GetFloat(), f[3].GetFloat(), f[4].GetFloat() });
            ++count;
        } while (result->NextRow());
    }
    const size_t dungeon_count = fresh->size();
    {
        std::unique_lock<std::shared_mutex> lock(routes_mutex_);
        generated_routes_ = std::move(fresh);
    }
    if (count == 0)
        TC_LOG_INFO("playerbot.v2",
            "[DungeonRoutes] {}.playerbot_dungeon_routes empty/absent — no route waypoints.",
            SharedDb());
    else
        TC_LOG_INFO("playerbot.v2",
            "[DungeonRoutes] loaded {} route waypoint(s) across {} dungeon(s).",
            count, dungeon_count);
    return count;
}

bool TakePullBackSpotTry(uint32_t instance_id, uint64_t mob_low, uint32_t now_ms)
{
    uint64_t const key = (uint64_t(instance_id) << 40) ^ mob_low;
    constexpr uint32_t kWindowMs = 10u * 60u * 1000u;
    constexpr uint8_t kMaxTries = 2;
    struct Tries { uint32_t first_ms = 0; uint8_t n = 0; };
    static std::mutex mtx;
    static std::unordered_map<uint64_t, Tries> tries;
    std::lock_guard<std::mutex> lk(mtx);
    if (tries.size() > 4096)
        for (auto it = tries.begin(); it != tries.end();)
            it = now_ms - it->second.first_ms > kWindowMs ? tries.erase(it) : std::next(it);
    Tries& t = tries[key];
    if (t.n == 0 || now_ms - t.first_ms > kWindowMs)
        t = Tries{ now_ms, 0 };
    if (t.n >= kMaxTries)
        return false;
    ++t.n;
    return true;
}

size_t DungeonScriptMgr::LoadPlaceTactics()
{
    // Rows: map_id, kind, value (a creature entry or spell id), the area (x, y, z, radius) and return point (rx, ry, rz) of a
    // pull-back spot. Unknown kinds are logged and skipped. Built off-lock, published with one swap, as the routes are.
    auto fresh = std::make_shared<PlaceTacticTable>();
    size_t count = 0;
    QueryResult result = CharacterDatabase.Query(fmt::format(
        "SELECT map_id, kind, value, x, y, z, radius, rx, ry, rz FROM {}.playerbot_v2_place_tactic WHERE enabled <> 0 ORDER BY map_id, id",
        SharedDb()).c_str());
    if (result)
    {
        do
        {
            Field* f = result->Fetch();
            uint32_t const map = f[0].GetUInt32();
            std::string const kind = f[1].GetString();
            uint32_t const value = f[2].GetUInt32();
            // A raid map's kill order, crowd control and movement belong to its raid rules (Bot/Raid, ApplyRaidAdvice): a kill-first row
            // in front of their weighted, per-role priorities, a cc or step-out row beside the raid brain's, or a pull back (raids never
            // pull back) would fight them. Only interrupts and ignores are merged there.
            if (Raid::RulesForMap(map) && map != 0 && map != 1 && kind != "interrupt" && kind != "ignore")   // 0 / 1: the continents' world-boss rules
            {
                TC_LOG_ERROR("playerbot.v2", "[PlaceTactics] map {} is a raid with its own raid rules: kind '{}' (value {}) skipped, "
                             "only interrupt and ignore rows apply there", map, kind, value);
                continue;
            }
            DungeonAdvice& a = (*fresh)[map];
            if (kind == "kill_first")        a.high_priority_kill_entries.push_back(value);
            else if (kind == "interrupt")    a.mandatory_interrupt_spells.push_back(value);
            else if (kind == "cc")           a.cc_priority_entries.push_back(value);
            else if (kind == "avoid_aura")   a.dangerous_auras.push_back(value);
            else if (kind == "ignore")       a.ignore_entries.push_back(value);
            else if (kind == "pull_alone")   a.pull_separately_entries.push_back(value);
            else if (kind == "pull_back")
            {
                DungeonAdvice::PullBackSpot p;
                p.x = f[3].GetFloat(); p.y = f[4].GetFloat(); p.z = f[5].GetFloat(); p.radius = f[6].GetFloat();
                p.rx = f[7].GetFloat(); p.ry = f[8].GetFloat(); p.rz = f[9].GetFloat();
                if (p.radius <= 0.f)
                {
                    TC_LOG_ERROR("playerbot.v2", "[PlaceTactics] map {} pull_back row has no radius: skipped", map);
                    continue;
                }
                // A return point inside its own area would send the tank to pull from where it already stands.
                DungeonAdvice self;
                self.pull_back_spots.push_back(p);
                if (FindPullBackSpot(self, p.rx, p.ry, p.rz))
                {
                    TC_LOG_ERROR("playerbot.v2", "[PlaceTactics] map {} pull_back row ({:.1f},{:.1f}) has its return point inside its own area: skipped",
                                 map, p.x, p.y);
                    continue;
                }
                a.pull_back_spots.push_back(p);
            }
            else
            {
                TC_LOG_ERROR("playerbot.v2", "[PlaceTactics] map {} unknown kind '{}' (value {}): skipped", map, kind, value);
                continue;
            }
            ++count;
        } while (result->NextRow());
    }
    size_t const maps = fresh->size();
    {
        std::unique_lock<std::shared_mutex> lock(routes_mutex_);
        place_tactics_ = std::move(fresh);
    }
    TC_LOG_INFO("playerbot.v2", "[PlaceTactics] loaded {} hand-written dungeon tactic(s) across {} map(s).", count, maps);
    return count;
}

size_t DungeonScriptMgr::LoadNavLinks()
{
    // Same hot-reload discipline as the routes: build off-lock, publish with
    // one brief exclusive swap. verified=0 rows are skipped — only rows a
    // human (or a future validated editor flow) marked good may steer bots.
    auto fresh = std::make_shared<NavLinkTable>();
    size_t count = 0;
    QueryResult result = CharacterDatabase.Query(fmt::format(
        "SELECT id, map_id, from_x, from_y, from_z, to_x, to_y, to_z, "
        "radius, bidirectional FROM {}.playerbot_nav_links WHERE verified=1 "
        "ORDER BY map_id, id", SharedDb()).c_str());
    if (result)
    {
        do
        {
            Field* f = result->Fetch();
            NavLink l;
            l.id            = f[0].GetUInt32();
            l.map_id        = f[1].GetUInt32();
            l.ax = f[2].GetFloat(); l.ay = f[3].GetFloat(); l.az = f[4].GetFloat();
            l.bx = f[5].GetFloat(); l.by = f[6].GetFloat(); l.bz = f[7].GetFloat();
            l.radius        = f[8].GetFloat();
            l.bidirectional = f[9].GetUInt8() != 0;
            if (l.radius <= 0.f) l.radius = 12.0f;
            (*fresh)[l.map_id].push_back(l);
            ++count;
        } while (result->NextRow());
    }
    {
        std::unique_lock<std::shared_mutex> lock(routes_mutex_);
        nav_links_ = std::move(fresh);
        link_hop_until_ms_.clear();
    }
    TC_LOG_INFO("playerbot.v2", "[NavLinks] loaded {} verified traversal link(s).", count);
    return count;
}

bool DungeonScriptMgr::TryClaimLinkHop(uint64_t bot_guid_low, uint32_t link_id, uint32_t now_ms)
{
    constexpr uint32_t kHopCooldownMs = 15000;
    const uint64_t key = (bot_guid_low << 20) ^ link_id;
    std::unique_lock<std::shared_mutex> lock(routes_mutex_);
    auto it = link_hop_until_ms_.find(key);
    if (it != link_hop_until_ms_.end() && now_ms < it->second)
        return false;
    link_hop_until_ms_[key] = now_ms + kHopCooldownMs;
    return true;
}

} // namespace Playerbot
