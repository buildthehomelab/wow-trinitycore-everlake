// PvpZoneTactics - see PvpZoneTactics.h.

#include "Bot/World/PvpZoneTactics.h"
#include "Bot/BotAI.h"
#include "Bot/BotSnapshot.h"
#include "Fleet/WorldPvpConfig.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SharedDefines.h"
#include "StringFormat.h"

#include <cmath>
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
};

struct Pos { uint64 spawn; uint32 map; float x, y, z; };

struct Table
{
    std::vector<Spot> hotspots, defends, silithyst;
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
    std::size_t const n = t->rows, g = t->geysers.size();
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(t);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} pvp zone tactic row(s) for the bots ({} Silithyst geysers).", n, g);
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
        if (!free_bot || (t->hotspots.empty() && t->silithyst.empty() && !carrying))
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

    // ---- A hotspot visit under way ----
    auto const mt = ai->manual_travel();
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
