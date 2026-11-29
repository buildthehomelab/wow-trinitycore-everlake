// WorldEventTactics - see WorldEventTactics.h.

#include "Bot/World/WorldEventTactics.h"
#include "Bot/BotAI.h"
#include "Bot/BotSnapshot.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "GameEventMgr.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "Player.h"
#include "SharedDefines.h"
#include "StringFormat.h"

#include <cmath>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace Playerbot::WorldEventTactics {

namespace {

struct Visit
{
    uint16 event = 0;
    uint8  team = 0;          // 0 both, 1 Alliance, 2 Horde
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 40.f;
    uint32 share = 0;         // percent
    uint8  level_min = 1, level_max = 255;
    uint32 linger_ms = 15u * 60u * 1000u;
};

struct Table
{
    std::vector<Visit> visits;
    std::unordered_map<uint32, std::vector<uint16>> call_to_arms;   // bg type -> events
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

// Per bot (guid low): the visit under way and, per event, until when it counts as visited (the rest of the occurrence) or decided
// against (the roll is made once an occurrence, not every tick).
struct BotVisits
{
    int32  visit = -1;                 // index into Table::visits (valid for the table it was taken from: a reload ends it)
    std::shared_ptr<Table const> table;
    uint32 travel_until = 0;           // give up the trip by then
    uint32 linger_until = 0;           // 0 = not arrived yet
    std::unordered_map<uint16, uint32> done_until;   // event -> ms
};
std::mutex                            g_bots_mtx;   // the snapshot builds may run on the build pool
std::unordered_map<uint64, BotVisits> g_bots;

uint32 EventLengthMs(uint16 event)
{
    auto const& events = sGameEventMgr->GetEventMap();
    if (event < events.size() && events[event].length)
        return std::min<uint32>(events[event].length, 20u * 24u * 60u) * 60u * 1000u;   // under int32 ms (Before)
    return 24u * 60u * 60u * 1000u;
}

// The same answer for the same bot and event all occurrence long.
uint32 Roll(uint64 bot_low, uint16 event)
{
    uint64 h = bot_low * 0x9E3779B97F4A7C15ull ^ (uint64(event) << 32) ^ uint64(GameTime::GetGameTime() / (6 * 3600));
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ull;
    h ^= h >> 32;
    return uint32(h % 100);
}

} // namespace

void Load()
{
    auto t = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT event_id, kind, team, map, x, y, z, radius, share, level_min, level_max, linger_min, value "
            "FROM `{}`.playerbot_v2_world_event_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            uint16 const event = uint16(f[0].GetUInt32());
            std::string const kind = f[1].GetString();
            if (kind == "visit")
            {
                Visit v;
                v.event = event;
                v.team = uint8(f[2].GetUInt32());
                v.map = f[3].GetUInt32();
                v.x = f[4].GetFloat();
                v.y = f[5].GetFloat();
                v.z = f[6].GetFloat();
                v.radius = std::max(10.f, f[7].GetFloat());
                v.share = std::min<uint32>(f[8].GetUInt32(), 100);
                v.level_min = uint8(f[9].GetUInt32());
                v.level_max = uint8(std::min<uint32>(f[10].GetUInt32(), 255));
                v.linger_ms = std::max<uint32>(f[11].GetUInt32(), 1) * 60u * 1000u;
                t->visits.push_back(v);
            }
            else if (kind == "call_to_arms" && f[12].GetUInt32())
                t->call_to_arms[f[12].GetUInt32()].push_back(event);
            else
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] world event tactic: event {} kind '{}' is not understood, row skipped.",
                    event, kind);
                continue;
            }
            ++t->rows;
        } while (res->NextRow());
    }
    std::size_t const n = t->rows;
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(t);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} world event tactic row(s) for the bots.", n);
}

std::size_t Count()
{
    return Current()->rows;
}

bool CallToArms(uint32 bg_type)
{
    auto t = Current();
    auto it = t->call_to_arms.find(bg_type);
    if (it == t->call_to_arms.end())
        return false;
    for (uint16 event : it->second)
        if (sGameEventMgr->IsActiveEvent(event))
            return true;
    return false;
}

void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap)
{
    WorldEventVisitState& out = snap.world_event;
    out.reset();
    if (!bot || !bot->IsInWorld() || !ai)
        return;
    auto t = Current();
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    bool const free_bot = !bot->GetGroup() && snap.owner_guid.IsEmpty() && !bot->GetMap()->Instanceable();

    std::lock_guard<std::mutex> lock(g_bots_mtx);
    auto it = g_bots.find(low);
    if (it == g_bots.end())
    {
        if (t->visits.empty() || !free_bot)
            return;
        it = g_bots.emplace(low, BotVisits{}).first;
    }
    BotVisits& bv = it->second;

    // A visit under way.
    if (bv.visit >= 0)
    {
        // The row the visit started from (its table is held), still in the table now (a reload that drops or disables the row
        // ends the visit; one that keeps it carries the visit on).
        Visit const* v = bv.table && size_t(bv.visit) < bv.table->visits.size() ? &bv.table->visits[bv.visit] : nullptr;
        bool still_listed = v && bv.table == t;
        if (v && !still_listed)
            for (Visit const& n : t->visits)
                if (n.event == v->event && n.map == v->map && std::fabs(n.x - v->x) < 1.f && std::fabs(n.y - v->y) < 1.f)
                    still_listed = true;
        bool end = !v || !still_listed || !free_bot || !sGameEventMgr->IsActiveEvent(v->event);
        if (!end && !bv.linger_until && !Before(now, bv.travel_until))
            end = true;   // never got there
        if (!end && bv.linger_until && !Before(now, bv.linger_until))
            end = true;   // stayed its while
        auto const mt = ai->manual_travel();
        bool const ours = v && mt.set && mt.map_id == v->map && std::fabs(mt.x - v->x) < 1.f && std::fabs(mt.y - v->y) < 1.f;
        if (!end && mt.set && !ours)
            end = true;   // another goal (an admin's goto, a trainer trip) took over
        if (end)
        {
            if (v)
            {
                bv.done_until[v->event] = now + EventLengthMs(v->event);
                TC_LOG_INFO("playerbot.v2", "[world_event] {} leaves event {} ({}).", bot->GetName(), v->event,
                            bv.linger_until ? "stayed its while" : "did not get there");
            }
            if (ours)
                ai->clear_manual_travel();
            bv.visit = -1;
            bv.table.reset();
            bv.linger_until = 0;
            return;
        }
        float const d = std::hypot(bot->GetPositionX() - v->x, bot->GetPositionY() - v->y);
        bool const there = bot->GetMapId() == v->map && d <= v->radius && std::fabs(bot->GetPositionZ() - v->z) < 15.0f;
        if (there && !bv.linger_until)
        {
            bv.linger_until = now + v->linger_ms;
            if (ours)
                ai->clear_manual_travel();
        }
        out.valid = true;
        out.event_id = v->event;
        out.map = v->map;
        out.x = v->x;
        out.y = v->y;
        out.z = v->z;
        out.radius = v->radius;
        out.arrived = bv.linger_until != 0;
        return;
    }

    // A new visit: one of the running events this bot is for, rolled once an occurrence.
    if (!free_bot || bot->IsInCombat() || !bot->IsAlive() || ai->manual_travel().set)
        return;
    uint8 const team = bot->GetTeam() == ALLIANCE ? 1 : 2;
    uint8 const level = bot->GetLevel();
    int32 pick = -1;
    float pick_d = 0.f;
    for (size_t i = 0; i < t->visits.size(); ++i)
    {
        Visit const& v = t->visits[i];
        if ((v.team && v.team != team) || level < v.level_min || level > v.level_max || !sGameEventMgr->IsActiveEvent(v.event))
            continue;
        if (auto d = bv.done_until.find(v.event); d != bv.done_until.end() && Before(now, d->second))
            continue;
        if (v.map != bot->GetMapId())
            continue;   // the event's site on this continent (its sites on the other one serve that one's bots)
        float const dist = std::hypot(bot->GetPositionX() - v.x, bot->GetPositionY() - v.y);
        if (pick < 0 || dist < pick_d)
        {
            pick = int32(i);
            pick_d = dist;
        }
    }
    if (pick < 0)
        return;
    Visit const& v = t->visits[pick];
    if (Roll(low, v.event) >= v.share)
    {
        bv.done_until[v.event] = now + EventLengthMs(v.event);   // not this bot, this time
        return;
    }
    bv.visit = pick;
    bv.table = t;
    bv.travel_until = now + 40u * 60u * 1000u;
    bv.linger_until = 0;
    ai->set_manual_travel(v.map, v.x, v.y, v.z);
    TC_LOG_INFO("playerbot.v2", "[world_event] {} goes to event {} ({:.0f} y away).", bot->GetName(), v.event, pick_d);
    out.valid = true;
    out.event_id = v.event;
    out.map = v.map;
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    out.radius = v.radius;
}

} // namespace Playerbot::WorldEventTactics
