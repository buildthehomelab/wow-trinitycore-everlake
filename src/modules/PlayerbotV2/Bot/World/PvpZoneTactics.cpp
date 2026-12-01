// PvpZoneTactics - see PvpZoneTactics.h.

#include "Bot/World/PvpZoneTactics.h"
#include "Bot/BotAI.h"
#include "Bot/BotSnapshot.h"
#include "Bot/BotRegistry.h"
#include "Bot/ChannelChat.h"
#include "Fleet/OwnerRegistry.h"
#include "Fleet/WorldPvpConfig.h"
#include "Services.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "MapManager.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SharedDefines.h"
#include "StringFormat.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <list>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace Playerbot::PvpZoneTactics {

namespace {

// The outdoor PvP script of Silithus (scripts/OutdoorPvP/OutdoorPvPSI): its objects, the carried aura and the turn-in triggers.
constexpr uint32 kSilithystGeyser  = 181598;
constexpr uint32 kSilithystMound   = 181597;
constexpr uint32 kSilithystFlag    = 29519;
constexpr uint32 kSilithusZone     = 1377;
constexpr uint32 kSilithusTriggerA = 4162;
constexpr uint32 kSilithusTriggerH = 4168;

struct Spot
{
    uint32 id = 0;            // row id
    uint32 zone = 0;
    uint8  team = 0;          // 0 both, 1 Alliance, 2 Horde
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 60.f;
    uint32 share = 0;
    uint8  level_min = 1, level_max = 255;
    uint32 linger_ms = 15u * 60u * 1000u;
    uint32 cooldown_ms = 120u * 60u * 1000u;
    uint32 value = 0;
    std::string name;         // a tower row: what the players call it (`note`)
    ObjectGuid::LowType spawn = 0;   // a tower row: its banner's spawn
};

struct Pos { uint64 spawn; uint32 map; float x, y, z; };

struct Table
{
    std::vector<Spot> hotspots, defends, silithyst, towers;
    std::unordered_map<uint32, uint32> attack_pct;          // zone -> pct
    std::unordered_map<uint32, std::string> notes;          // zone -> text
    std::vector<Pos> geysers;                               // Silithyst geyser spawns
    std::size_t rows = 0;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();

std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}

bool Before(uint32 now, uint32 until) { return int32(until - now) > 0; }

// A tower (the banner of a control zone, such as the four of the Eastern Plaguelands) as Tick last saw it.
constexpr uint32 kTowerCap = 5;              // bots of a side sent to one tower at a time (more do not take it faster)
constexpr uint32 kTowerCallEveryMs = 5u * 60u * 1000u;
constexpr uint32 kTowerSeenMs = 15000;
constexpr uint32 kTowerStayMs = 2u * 60u * 1000u;   // a bot stays this long at a tower its side has taken in full
struct LiveTower
{
    uint32 id = 0;                       // the row
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f;
    uint8  owner = 0;                    // 0 neutral, 1 Alliance, 2 Horde (the bar past the neutral band)
    uint8  full = 0;                     // the side that holds it at the end of the bar, 0 none
    std::array<uint32, 3> in{};          // players inside its zone who count (flagged, alive), by side
    std::array<uint32, 3> coming{};      // bots on their way to it or at it, by side
};
struct Live
{
    std::vector<LiveTower> towers;
};
std::shared_ptr<Live const> g_live = std::make_shared<Live const>();
std::shared_ptr<Live const> CurrentLive()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_live;
}
std::unordered_map<uint64, uint32> g_tower_call;   // (row << 2 | side) -> ms of the last call for help (Tick, world thread)

// What a bot of `team` wants at a tower: 2 = defend (its own, enemies inside), 1 = take it (not its own in full), 0 = nothing.
uint32 TowerNeed(LiveTower const& l, uint8 team)
{
    uint8 const enemy = team == 1 ? 2 : 1;
    if (l.owner == team && l.in[enemy] > 0)
        return 2;
    if (l.full != team)
        return 1;
    return l.in[enemy] > 0 ? 2 : 0;
}

char const* const kTowerCallWords[] = {
    "{enemy} are taking {tower}!",
    "need help at {tower}, {enemy} capping it",
    "{tower} under attack, {enemy} on the flag",
    "anyone near {tower}? {enemy} there",
};

// The same answer for the same bot and row for six hours.
uint32 Roll(uint64 bot_low, uint32 salt)
{
    uint64 h = bot_low * 0x9E3779B97F4A7C15ull ^ (uint64(salt) << 24) ^ uint64(GameTime::GetGameTime() / (6 * 3600));
    h ^= h >> 31;
    h *= 0x94D049BB133111EBull;
    h ^= h >> 29;
    return uint32(h % 100);
}

uint64 Window() { return uint64(GameTime::GetGameTime() / (6 * 3600)); }

struct BotState
{
    // Hotspot under way.
    uint32 hot_id = 0;                          // 0 = none
    std::shared_ptr<Table const> hot_table;     // the table the visit was taken from
    std::size_t hot_index = 0;
    uint32 travel_until = 0;
    uint32 linger_until = 0;
    std::unordered_map<uint32, uint32> done_until;   // row id -> ms
    // Silithyst gathering.
    uint64 sil_window = 0;                      // the 6 h window the roll was made in (0 = never)
    bool   sil_on = false;
    uint32 sil_until = 0;
    std::unordered_map<uint64, uint32> geyser_tried;   // geyser spawn id -> ms until it may be back
    // Tower duty (`tower` rows): rolled once a 6 h window, it lasts linger_min minutes of it.
    uint64 tw_window = 0;
    bool   tw_on = false;
    uint32 tw_until = 0;
    uint32 tower_id = 0;                        // the tower the bot is going to or stands at (0 = none)
    uint32 tower_seen = 0;                      // ms of the last build that kept it there (Tick counts it while fresh)
    uint32 tower_travel_until = 0;
    uint32 tower_held_since = 0;                // ms its side first held it in full with the bot there (0 = not yet)
    uint8  team = 0;
};
std::mutex                          g_bots_mtx;   // the snapshot builds may run on the build pool
std::unordered_map<uint64, BotState> g_bots;

bool TeamOk(uint8 row_team, uint8 team) { return !row_team || row_team == team; }

} // namespace

void Load()
{
    auto t = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT id, zone, kind, team, map, x, y, z, radius, share, level_min, level_max, linger_min, value, note "
            "FROM `{}`.playerbot_v2_pvp_zone_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            Spot s;
            s.id = f[0].GetUInt32();
            s.zone = f[1].GetUInt32();
            std::string const kind = f[2].GetString();
            s.team = uint8(f[3].GetUInt32());
            s.map = f[4].GetUInt32();
            s.x = f[5].GetFloat();
            s.y = f[6].GetFloat();
            s.z = f[7].GetFloat();
            s.radius = std::max(10.f, f[8].GetFloat());
            s.share = std::min<uint32>(f[9].GetUInt32(), 100);
            s.level_min = uint8(std::min<uint32>(f[10].GetUInt32(), 255));
            s.level_max = uint8(std::min<uint32>(f[11].GetUInt32(), 255));
            s.linger_ms = std::clamp<uint32>(f[12].GetUInt32(), 1, 24 * 60) * 60u * 1000u;
            s.value = f[13].GetUInt32();
            if (kind == "attack_pct")
                t->attack_pct[s.zone] = std::min<uint32>(s.value, 100);
            else if (kind == "hotspot")
            {
                s.cooldown_ms = std::clamp<uint32>(s.value ? s.value : 120, 10, 7 * 24 * 60) * 60u * 1000u;
                t->hotspots.push_back(s);
            }
            else if (kind == "defend")
                t->defends.push_back(s);
            else if (kind == "silithyst")
                t->silithyst.push_back(s);
            else if (kind == "tower")
            {
                s.name = f[14].GetString();
                t->towers.push_back(s);
            }
            else if (kind == "note")
            {
                std::string const note = f[14].GetString();
                if (note.empty())
                    continue;
                std::string& n = t->notes[s.zone];
                n += n.empty() ? note : " " + note;
            }
            else
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] pvp zone tactic {}: kind '{}' is not understood, row skipped.", s.id, kind);
                continue;
            }
            ++t->rows;
        } while (res->NextRow());
    }
    if (!t->silithyst.empty())
        for (auto const& [low, data] : sObjectMgr->GetAllGameObjectData())
            if (data.id == kSilithystGeyser)
                t->geysers.push_back(Pos{ uint64(low), uint32(data.mapId), data.spawnPoint.GetPositionX(), data.spawnPoint.GetPositionY(),
                                          data.spawnPoint.GetPositionZ() });
    // The towers' banners: `value` is the control zone gameobject; its spawn is where the tower is.
    for (auto it = t->towers.begin(); it != t->towers.end();)
    {
        GameObjectTemplate const* gi = sObjectMgr->GetGameObjectTemplate(it->value);
        bool found = false;
        if (gi && gi->type == GAMEOBJECT_TYPE_CONTROL_ZONE)
            for (auto const& [low, data] : sObjectMgr->GetAllGameObjectData())
                if (data.id == it->value)
                {
                    it->spawn = low;
                    it->map = data.mapId;
                    it->x = data.spawnPoint.GetPositionX();
                    it->y = data.spawnPoint.GetPositionY();
                    it->z = data.spawnPoint.GetPositionZ();
                    found = true;
                    break;
                }
        if (!found)
        {
            TC_LOG_WARN("server.loading", "[PlayerbotV2] pvp zone tactic {}: gameobject {} is not a spawned control zone, tower row skipped.",
                        it->id, it->value);
            --t->rows;
            it = t->towers.erase(it);
            continue;
        }
        if (it->name.empty())
            it->name = "the tower";
        ++it;
    }
    std::size_t const n = t->rows, g = t->geysers.size();
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(t);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} pvp zone tactic row(s) for the bots ({} Silithyst geysers, {} towers).", n, g,
                Current()->towers.size());
}

std::size_t Count()
{
    return Current()->rows;
}

uint32 AttackPct(uint32 zone)
{
    auto t = Current();
    auto it = t->attack_pct.find(zone);
    return it == t->attack_pct.end() ? 0 : it->second;
}

std::string NoteFor(uint32 zone)
{
    auto t = Current();
    auto it = t->notes.find(zone);
    return it == t->notes.end() ? std::string() : it->second;
}

void Tick(uint32 now_ms)
{
    auto t = Current();
    auto live = std::make_shared<Live>();
    if (!t->towers.empty())
    {
        // Who is on which tower (built lately), by side; and one of each side's tower bots per row to call for help.
        std::unordered_map<uint32, std::array<uint32, 3>> coming;
        std::unordered_map<uint64, uint64> caller;   // (row << 2 | side) -> bot
        {
            std::lock_guard<std::mutex> lock(g_bots_mtx);
            for (auto const& [low, bs] : g_bots)
                if (bs.tower_id && bs.team && Before(now_ms, bs.tower_seen + kTowerSeenMs))
                {
                    ++coming[bs.tower_id][bs.team];
                    caller.emplace((uint64(bs.tower_id) << 2) | bs.team, low);
                }
        }
        for (Spot const& s : t->towers)
        {
            LiveTower l;
            l.id = s.id;
            l.map = s.map;
            l.x = s.x;
            l.y = s.y;
            l.z = s.z;
            l.coming = coming[s.id];
            GameObject* go = nullptr;
            if (Map* map = sMapMgr->FindMap(s.map, 0))
            {
                auto bounds = map->GetGameObjectBySpawnIdStore().equal_range(s.spawn);
                for (auto itr = bounds.first; itr != bounds.second && !go; ++itr)
                    if (itr->second->IsInWorld())
                        go = itr->second;
            }
            // Its grid not loaded: nobody near, and it loads at its starting value (neutral for the Plaguelands towers).
            if (go)
            {
                auto const& cz = go->GetGOInfo()->controlZone;
                float const v = go->GetControlZoneValue();
                float const half = float(cz.neutralPercent) / 2.f;
                if (v >= 0.f)
                {
                    l.owner = v < 50.f - half ? 2 : v > 50.f + half ? 1 : 0;
                    l.full = v >= 99.5f ? 1 : v <= 0.5f ? 2 : 0;
                }
                std::list<Player*> near;
                go->GetPlayerListInGrid(near, float(cz.radius));
                for (Player* p : near)
                    if (p && p->IsOutdoorPvPActive())
                        ++l.in[p->GetTeam() == ALLIANCE ? 1 : 2];
                // One of its side's own on it: the enemies are taking it - one of that side's tower bots asks for help in General.
                for (uint8 side : { uint8(1), uint8(2) })
                {
                    uint8 const enemy = side == 1 ? 2 : 1;
                    if (l.owner != side || l.in[enemy] <= l.in[side])
                        continue;
                    uint64 const key = (uint64(s.id) << 2) | side;
                    auto c = caller.find(key);
                    if (c == caller.end())
                        continue;
                    auto lc = g_tower_call.find(key);
                    if (lc != g_tower_call.end() && Before(now_ms, lc->second + kTowerCallEveryMs))
                        continue;
                    std::string text = kTowerCallWords[urand(0, uint32(std::size(kTowerCallWords)) - 1)];
                    auto fill = [&](std::string const& tag, std::string const& value)
                    {
                        for (std::size_t p = text.find(tag); p != std::string::npos; p = text.find(tag, p + value.size()))
                            text.replace(p, tag.size(), value);
                    };
                    fill("{tower}", s.name);
                    fill("{enemy}", enemy == 1 ? "Alliance" : "Horde");
                    ::Playerbot::V2::ChannelChat::Post(BotId(c->second), 1, text, GameTime::GetGameTimeMS() + urand(1000, 5000));
                    g_tower_call[key] = now_ms;
                    TC_LOG_INFO("playerbot.v2", "[pvp_zone] tower {} ({}): {} {} inside, {} calls for help.", s.id, s.name,
                                l.in[enemy], enemy == 1 ? "Alliance" : "Horde", c->second);
                }
            }
            live->towers.push_back(l);
        }
        for (auto it = g_tower_call.begin(); it != g_tower_call.end();)
            it = Before(now_ms, it->second + kTowerCallEveryMs) ? std::next(it) : g_tower_call.erase(it);
    }
    std::lock_guard<std::mutex> lock(g_mtx);
    g_live = std::move(live);
}

void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap)
{
    PvpZoneState& out = snap.pvp_zone;
    out.reset();
    if (!bot || !bot->IsInWorld() || !ai)
        return;
    auto t = Current();
    bool const free_bot = !bot->GetGroup() && snap.owner_guid.IsEmpty() && !bot->GetMap()->Instanceable() && !bot->InBattleground();
    bool const carrying = bot->HasAura(kSilithystFlag);
    // World PvP on (Playerbot.World.Pvp.Enable on a PvP or free-for-all realm): town defence and Silithyst gathering flag the bot, so
    // a normal realm has neither. A bot carrying Silithyst (a player's realm rules gave it) still takes it home.
    ::Playerbot::V2::Fleet::LiveWorldPvp const w = ::Playerbot::V2::Fleet::CurrentWorldPvp();
    bool const pvp_on = w.cfg.enable && w.realm != ::Playerbot::V2::Fleet::RealmPvp::None;
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    uint32 const zone = bot->GetZoneId();
    uint8 const team = bot->GetTeam() == ALLIANCE ? 1 : 2;
    uint8 const level = bot->GetLevel();
    float const bx = bot->GetPositionX(), by = bot->GetPositionY(), bz = bot->GetPositionZ();

    // ---- The friendly town the bot stands in ----
    for (Spot const& d : t->defends)
        if (free_bot && pvp_on && d.zone == zone && d.map == bot->GetMapId() && TeamOk(d.team, team)
            && std::hypot(bx - d.x, by - d.y) <= d.radius && std::fabs(bz - d.z) < 40.f)
        {
            out.def_valid = true;
            out.def_x = d.x;
            out.def_y = d.y;
            out.def_z = d.z;
            out.def_radius = d.radius;
            break;
        }

    std::lock_guard<std::mutex> lock(g_bots_mtx);
    auto it = g_bots.find(low);
    if (it == g_bots.end())
    {
        if (!free_bot || (t->hotspots.empty() && t->silithyst.empty() && t->towers.empty() && !carrying))
            return;
        it = g_bots.emplace(low, BotState{}).first;
    }
    BotState& bs = it->second;

    // ---- Silithus: carry Silithyst home, or gather it ----
    if (free_bot && (carrying || (pvp_on && zone == kSilithusZone && !t->silithyst.empty())))
    {
        Spot const* row = nullptr;
        for (Spot const& s : t->silithyst)
            if (TeamOk(s.team, team) && (!s.zone || s.zone == zone))
            {
                row = &s;
                break;
            }
        uint32 const trigger = row && row->value ? row->value : (team == 1 ? kSilithusTriggerA : kSilithusTriggerH);
        AreaTriggerEntry const* at = sAreaTriggerStore.LookupEntry(trigger);
        if (carrying && at && at->ContinentID == bot->GetMapId())
        {
            out.sil_carrying = true;
            out.sil_trigger = trigger;
            out.sil_tx = at->Pos.X;
            out.sil_ty = at->Pos.Y;
            out.sil_tz = at->Pos.Z;
            out.sil_tr = at->Radius > 0.f ? at->Radius : std::max(1.f, std::min(at->BoxLength, at->BoxWidth) * 0.5f);
        }
        else if (!carrying && pvp_on && row && zone == kSilithusZone && level >= row->level_min && level <= row->level_max)
        {
            // One roll a 6 h window; a bot picked gathers for linger_min minutes of it.
            if (bs.sil_window != Window())
            {
                bs.sil_window = Window();
                bs.sil_on = Roll(low, 0x53494Cu + row->id) < row->share;
                bs.sil_until = now + row->linger_ms;
                bs.geyser_tried.clear();
            }
            if (bs.sil_on && Before(now, bs.sil_until) && !ai->manual_travel().set)
            {
                out.sil_gatherer = true;
                out.sil_trigger = trigger;
                // A geyser, or a mound a carrier dropped, in sight and ready.
                // Ready: spawned, closed, not being used or just used (a goober keeps GO_STATE_READY while in use).
                auto ready = [](GameObject const* g)
                {
                    return g && g->isSpawned() && g->GetGoState() == GO_STATE_READY && g->getLootState() == GO_READY
                        && !g->HasFlag(GO_FLAG_IN_USE);
                };
                GameObject* go = bot->FindNearestGameObject(kSilithystMound, 60.f);
                if (!ready(go))
                    go = bot->FindNearestGameObject(kSilithystGeyser, 60.f);
                if (ready(go))
                {
                    out.sil_go = go->GetGUID();
                    out.sil_gx = go->GetPositionX();
                    out.sil_gy = go->GetPositionY();
                    out.sil_gz = go->GetPositionZ();
                }
                else
                {
                    // None in sight: the geyser spawns near the bot that are gone (used, waiting on their respawn) are left for a
                    // while, and the bot walks to the nearest of the others.
                    std::size_t pick = SIZE_MAX;
                    float pick_d = 0.f;
                    for (std::size_t i = 0; i < t->geysers.size(); ++i)
                    {
                        Pos const& g = t->geysers[i];
                        if (g.map != bot->GetMapId())
                            continue;
                        float const d = std::hypot(bx - g.x, by - g.y);
                        if (d < 40.f)
                        {
                            bs.geyser_tried[g.spawn] = now + 200u * 1000u;   // the geysers respawn in 3 minutes
                            continue;
                        }
                        if (auto tr = bs.geyser_tried.find(g.spawn); tr != bs.geyser_tried.end())
                        {
                            if (Before(now, tr->second))
                                continue;
                            bs.geyser_tried.erase(tr);
                        }
                        if (pick == SIZE_MAX || d < pick_d)
                        {
                            pick = i;
                            pick_d = d;
                        }
                    }
                    if (pick != SIZE_MAX)
                    {
                        out.sil_seek = true;
                        out.sil_sx = t->geysers[pick].x;
                        out.sil_sy = t->geysers[pick].y;
                        out.sil_sz = t->geysers[pick].z;
                    }
                }
            }
        }
        if (out.sil_carrying || out.sil_gatherer)
            return;   // no hotspot trip meanwhile
    }

    auto const mt = ai->manual_travel();

    // ---- The towers of the zone (`tower` rows): take them, hold them ----
    bs.team = team;
    if (!bs.hot_id && !t->towers.empty())
    {
        Spot const* duty = nullptr;
        for (Spot const& s : t->towers)
            if (s.zone == zone && TeamOk(s.team, team) && level >= s.level_min && level <= s.level_max)
            {
                duty = &s;
                break;
            }
        // One roll a 6 h window, for a hunter in the zone (hunters keep the flag on: only flagged players move a tower's bar).
        if (duty && free_bot && pvp_on && bs.tw_window != Window())
        {
            bs.tw_window = Window();
            bs.tw_on = ::Playerbot::V2::Fleet::IsPvpHunter(w.cfg, w.realm, low) && Roll(low, 0x544F57u + duty->id) < duty->share;
            bs.tw_until = now + duty->linger_ms;
        }
        bool const on = duty && free_bot && pvp_on && bs.tw_on && Before(now, bs.tw_until) && !snap.world_event.valid;
        auto live = CurrentLive();
        auto find = [&](uint32 id) -> LiveTower const*
        {
            for (LiveTower const& l : live->towers)
                if (l.id == id)
                    return &l;
            return nullptr;
        };
        auto spot = [&](uint32 id) -> Spot const*
        {
            for (Spot const& s : t->towers)
                if (s.id == id)
                    return &s;
            return nullptr;
        };
        auto stop = [&](char const* why)
        {
            Spot const* s = spot(bs.tower_id);
            if (s && mt.set && mt.map_id == s->map && std::fabs(mt.x - s->x) < 1.f && std::fabs(mt.y - s->y) < 1.f)
                ai->clear_manual_travel();
            TC_LOG_INFO("playerbot.v2", "[pvp_zone] {} leaves tower {} ({}).", bot->GetName(), bs.tower_id, why);
            bs.tower_id = 0;
            bs.tower_held_since = 0;
        };
        if (bs.tower_id)
        {
            Spot const* s = spot(bs.tower_id);
            LiveTower const* l = find(bs.tower_id);
            bool const ours = s && mt.set && mt.map_id == s->map && std::fabs(mt.x - s->x) < 1.f && std::fabs(mt.y - s->y) < 1.f;
            if (!on || !s || !l || bot->GetMapId() != s->map)
                stop("its duty is over");
            else if (mt.set && !ours)
                stop("another goal took over");
            else if (!Before(now, bs.tower_travel_until) && std::hypot(bx - s->x, by - s->y) > 60.f)
                stop("did not get there");
            else
            {
                // Its side holds it in full and no enemy is there: a little while more, then on to the next.
                bool const there = std::hypot(bx - s->x, by - s->y) <= 60.f;
                if (TowerNeed(*l, team) == 0 && !there)
                    stop("its side took it before the bot got there");
                else if (TowerNeed(*l, team) == 0)
                {
                    if (!bs.tower_held_since)
                        bs.tower_held_since = now;
                    else if (!Before(now, bs.tower_held_since + kTowerStayMs))
                        stop("its side holds it");
                }
                else
                    bs.tower_held_since = 0;
            }
        }
        if (on && !bs.tower_id && bot->IsAlive() && !bot->IsInCombat() && !mt.set)
        {
            // The tower that needs the bot most: its own being taken first, then the nearest one its side does not hold in full;
            // a tower with enough of its side going already is left to them.
            LiveTower const* best = nullptr;
            uint32 best_need = 0;
            float best_d = 0.f;
            for (LiveTower const& l : live->towers)
            {
                Spot const* s = spot(l.id);
                if (!s || s->zone != zone || l.map != bot->GetMapId() || !TeamOk(s->team, team))
                    continue;
                uint32 const need = TowerNeed(l, team);
                if (!need)
                    continue;
                // How many of its side are on it now (Tick's count is up to 5 s old: a whole group leaving a tower together would all
                // pick the same next one).
                uint32 coming = 0;
                for (auto const& [other, ob] : g_bots)
                    if (ob.tower_id == l.id && ob.team == team && Before(now, ob.tower_seen + kTowerSeenMs))
                        ++coming;
                if (coming >= kTowerCap)
                    continue;
                float const d = std::hypot(bx - l.x, by - l.y);
                if (!best || need > best_need || (need == best_need && d < best_d))
                {
                    best = &l;
                    best_need = need;
                    best_d = d;
                }
            }
            if (best)
            {
                bs.tower_id = best->id;
                bs.tower_held_since = 0;
                bs.tower_travel_until = now + 15u * 60u * 1000u;
                bs.tower_seen = now;   // counted at once by the next bot's pick
                if (best_d > 60.f)
                    ai->set_manual_travel(best->map, best->x, best->y, best->z);
                TC_LOG_INFO("playerbot.v2", "[pvp_zone] {} lvl={} goes to {} tower {} ({:.0f} y away).", bot->GetName(), uint32(level),
                            best_need == 2 ? "defend" : "take", best->id, best_d);
            }
        }
        if (bs.tower_id && bot->IsAlive())
        {
            Spot const* s = spot(bs.tower_id);
            bs.tower_seen = now;
            float const d = std::hypot(bx - s->x, by - s->y);
            // There within 60 y: the travel goal goes, idle:pvp_hotspot_linger walks the rest and keeps it on the flag.
            auto const cur = ai->manual_travel();
            bool const going = cur.set && cur.map_id == s->map && std::fabs(cur.x - s->x) < 1.f && std::fabs(cur.y - s->y) < 1.f;
            if (d <= 60.f && std::fabs(bz - s->z) < 40.f)
            {
                if (going)
                    ai->clear_manual_travel();
            }
            else if (!cur.set && !bot->IsInCombat() && d > 150.f)
            {
                // Away from it with no goal (back from the graveyard after a death there): go back.
                ai->set_manual_travel(s->map, s->x, s->y, s->z);
                bs.tower_travel_until = now + 15u * 60u * 1000u;
            }
            out.hot_valid = true;
            out.hot_id = s->id;
            out.hot_map = s->map;
            out.hot_x = s->x;
            out.hot_y = s->y;
            out.hot_z = s->z;
            out.hot_radius = s->radius;
            out.hot_arrived = d <= s->radius * 1.5f;
            out.tower = true;
            return;
        }
    }

    // ---- A hotspot visit under way ----
    if (bs.hot_id)
    {
        Spot const* v = bs.hot_table && bs.hot_index < bs.hot_table->hotspots.size() ? &bs.hot_table->hotspots[bs.hot_index] : nullptr;
        bool still_listed = v && bs.hot_table == t;
        if (v && !still_listed)
            for (Spot const& n : t->hotspots)
                if (n.id == v->id && n.map == v->map && std::fabs(n.x - v->x) < 1.f && std::fabs(n.y - v->y) < 1.f)
                    still_listed = true;
        bool const ours = v && mt.set && mt.map_id == v->map && std::fabs(mt.x - v->x) < 1.f && std::fabs(mt.y - v->y) < 1.f;
        bool end = !v || !still_listed || !free_bot || bot->GetMapId() != v->map;   // grouped, hired, in a BG: the trip ends
        if (!end && !bs.linger_until && !Before(now, bs.travel_until))
            end = true;   // never got there
        if (!end && bs.linger_until && !Before(now, bs.linger_until))
            end = true;   // stayed its while
        if (!end && mt.set && !ours)
            end = true;   // another goal took over
        if (end)
        {
            if (v)
            {
                bs.done_until[v->id] = now + v->cooldown_ms;
                TC_LOG_INFO("playerbot.v2", "[pvp_zone] {} leaves hotspot {} ({}).", bot->GetName(), v->id,
                            bs.linger_until ? "stayed its while" : "did not get there");
            }
            if (ours)
                ai->clear_manual_travel();
            bs.hot_id = 0;
            bs.hot_table.reset();
            bs.linger_until = 0;
            return;
        }
        float const d = std::hypot(bx - v->x, by - v->y);
        if (!bs.linger_until && d <= v->radius && std::fabs(bz - v->z) < 15.f)
        {
            bs.linger_until = now + v->linger_ms;
            if (ours)
                ai->clear_manual_travel();
        }
        out.hot_valid = true;
        out.hot_id = v->id;
        out.hot_map = v->map;
        out.hot_x = v->x;
        out.hot_y = v->y;
        out.hot_z = v->z;
        out.hot_radius = v->radius;
        out.hot_arrived = bs.linger_until != 0;
        return;
    }

    // ---- A new hotspot visit: hunters only (they start the fights), in the hotspot's own zone ----
    if (!free_bot || t->hotspots.empty() || bot->IsInCombat() || !bot->IsAlive() || mt.set || snap.world_event.valid)
        return;
    if (!::Playerbot::V2::Fleet::IsPvpHunter(w.cfg, w.realm, low))
        return;
    for (std::size_t i = 0; i < t->hotspots.size(); ++i)
    {
        Spot const& v = t->hotspots[i];
        if (v.zone != zone || v.map != bot->GetMapId() || !TeamOk(v.team, team) || level < v.level_min || level > v.level_max)
            continue;
        if (auto d = bs.done_until.find(v.id); d != bs.done_until.end())
        {
            if (Before(now, d->second))
                continue;
            bs.done_until.erase(d);   // an old entry left alone would read as a cooldown again once the ms clock wraps
        }
        if (Roll(low, v.id) >= v.share)
        {
            bs.done_until[v.id] = now + v.cooldown_ms;   // not this bot, this time
            continue;
        }
        if (std::hypot(bx - v.x, by - v.y) <= v.radius)
        {
            bs.done_until[v.id] = now + v.cooldown_ms;   // already there: no trip
            continue;
        }
        bs.hot_id = v.id;
        bs.hot_table = t;
        bs.hot_index = i;
        bs.travel_until = now + 20u * 60u * 1000u;
        bs.linger_until = 0;
        ai->set_manual_travel(v.map, v.x, v.y, v.z);
        TC_LOG_INFO("playerbot.v2", "[pvp_zone] {} lvl={} goes to hotspot {} in zone {} ({:.0f} y away).", bot->GetName(),
                    uint32(level), v.id, zone, std::hypot(bx - v.x, by - v.y));
        out.hot_valid = true;
        out.hot_id = v.id;
        out.hot_map = v.map;
        out.hot_x = v.x;
        out.hot_y = v.y;
        out.hot_z = v.z;
        out.hot_radius = v.radius;
        return;
    }
}

} // namespace Playerbot::PvpZoneTactics
