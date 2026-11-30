// WorldBossTactics - see WorldBossTactics.h.

#include "Bot/World/WorldBossTactics.h"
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
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "MapManager.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SharedDefines.h"
#include "StringFormat.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace Playerbot::WorldBossTactics {

namespace {

struct Row
{
    uint32 id = 0;
    uint32 entry = 0;
    float  radius = 60.f;
    uint32 share = 0;
    uint8  level_min = 1, level_max = 255;
    uint32 linger_ms = 30u * 60u * 1000u;
    uint32 value = 0;
    std::string note;
};

struct Boss
{
    uint32 entry = 0;
    ObjectGuid::LowType spawn = 0;
    uint32 map = 0;
    std::vector<Row> avoid, announce, gather;
};

struct Table
{
    std::vector<Boss> bosses;
    std::size_t rows = 0;
};

// What Tick saw: the living bosses.
struct Live
{
    uint32 entry = 0;
    uint32 map = 0;
    ObjectGuid guid;
    float  x = 0.f, y = 0.f, z = 0.f;
    bool   engaged = false;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();
std::shared_ptr<std::vector<Live> const> g_live = std::make_shared<std::vector<Live> const>();

std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}
std::shared_ptr<std::vector<Live> const> CurrentLive()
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

// Tick's own memory (world thread only): which bosses were announced this time up, and since when the avoid zones are set.
std::unordered_map<uint32, bool> g_announced;   // entry -> announced since it was last seen dead
std::unordered_map<uint32, Live> g_last_alive;  // entry -> where it was last seen alive (kept while its grid is unloaded, till a death is seen)
std::vector<uint32>              g_zones;       // entries with an avoid zone set

uint64 ZoneKey(uint32 entry) { return (uint64(0x57424F53u) << 32) | entry; }   // "WBOS"

struct BotVisit
{
    uint32 entry = 0;                 // 0 = none
    uint32 travel_until = 0;
    uint32 linger_until = 0;
    float  wx = 0.f, wy = 0.f, wz = 0.f, radius = 0.f;
    std::unordered_map<uint32, uint32> done_until;   // entry -> ms
};
std::mutex                            g_bots_mtx;   // the snapshot builds may run on the build pool
std::unordered_map<uint64, BotVisit>  g_bots;

bool IsBot(ObjectGuid const& g)
{
    return Services::Registry().has(BotId(g.GetCounter()));
}

} // namespace

void Load()
{
    auto t = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    std::unordered_map<uint32, std::size_t> by_entry;
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT id, entry, kind, radius, share, level_min, level_max, linger_min, value, note "
            "FROM `{}`.playerbot_v2_world_boss_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            Row r;
            r.id = f[0].GetUInt32();
            r.entry = f[1].GetUInt32();
            std::string const kind = f[2].GetString();
            r.radius = std::max(10.f, f[3].GetFloat());
            r.share = std::min<uint32>(f[4].GetUInt32(), 100);
            r.level_min = uint8(std::min<uint32>(f[5].GetUInt32(), 255));
            r.level_max = uint8(std::min<uint32>(f[6].GetUInt32(), 255));
            r.linger_ms = std::clamp<uint32>(f[7].GetUInt32(), 1, 24 * 60) * 60u * 1000u;
            r.value = f[8].GetUInt32();
            r.note = f[9].GetString();
            if (kind != "avoid" && kind != "announce" && kind != "gather")
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] world boss tactic {}: kind '{}' is not understood, row skipped.", r.id, kind);
                continue;
            }
            auto it = by_entry.find(r.entry);
            if (it == by_entry.end())
            {
                // The boss's spawn (each world boss has one, on its continent).
                Boss b;
                b.entry = r.entry;
                for (auto const& [spawn, data] : sObjectMgr->GetAllCreatureData())
                    if (data.id == r.entry)
                    {
                        b.spawn = spawn;
                        b.map = data.mapId;
                        break;
                    }
                if (!b.spawn)
                {
                    TC_LOG_WARN("server.loading", "[PlayerbotV2] world boss tactic {}: creature {} has no spawn, row skipped.", r.id, r.entry);
                    continue;
                }
                it = by_entry.emplace(r.entry, t->bosses.size()).first;
                t->bosses.push_back(std::move(b));
            }
            Boss& b = t->bosses[it->second];
            if (kind == "avoid")
                b.avoid.push_back(r);
            else if (kind == "announce")
            {
                if (r.note.empty())
                    continue;
                b.announce.push_back(r);
            }
            else
                b.gather.push_back(r);
            ++t->rows;
        } while (res->NextRow());
    }
    std::size_t const n = t->rows, nb = t->bosses.size();
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(t);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} world boss tactic row(s) for the bots ({} bosses).", n, nb);
}

std::size_t Count()
{
    return Current()->rows;
}

void Tick(uint32 /*now_ms*/)
{
    auto t = Current();
    auto live = std::make_shared<std::vector<Live>>();
    std::vector<uint32> zones;
    time_t const now_s = GameTime::GetGameTime();
    for (Boss const& b : t->bosses)
    {
        Map* map = sMapMgr->FindMap(b.map, 0);
        if (!map)
            continue;
        Creature* c = nullptr;
        bool seen_dead = map->GetCreatureRespawnTime(b.spawn) > now_s;
        auto bounds = map->GetCreatureBySpawnIdStore().equal_range(b.spawn);
        for (auto itr = bounds.first; itr != bounds.second; ++itr)
        {
            if (itr->second->IsAlive() && itr->second->IsInWorld())
                c = itr->second;
            else
                seen_dead = true;
        }
        if (seen_dead && !c)
        {
            g_announced[b.entry] = false;   // the next time it is up is a new spawn
            g_last_alive.erase(b.entry);
        }
        if (!c)
        {
            // Its grid not loaded (nobody near): unknown, not dead. The bots on their way keep going on where it was last seen.
            if (auto la = g_last_alive.find(b.entry); la != g_last_alive.end())
            {
                Live l = la->second;
                l.engaged = false;
                live->push_back(l);
                for (Row const& r : b.avoid)
                {
                    DeathHotspots::Instance().SetZone(ZoneKey(b.entry), b.map, l.x, l.y, r.radius, r.level_min);
                    zones.push_back(b.entry);
                    break;
                }
            }
            continue;
        }

        Live l;
        l.entry = b.entry;
        l.map = b.map;
        l.guid = c->GetGUID();
        l.x = c->GetPositionX();
        l.y = c->GetPositionY();
        l.z = c->GetPositionZ();
        if (c->IsInCombat())
        {
            Unit const* v = c->GetVictim();
            l.engaged = v && v->GetTypeId() == TYPEID_PLAYER && !IsBot(v->GetGUID());
            for (Unit const* a : c->getAttackers())
                if (!l.engaged && a && a->GetTypeId() == TYPEID_PLAYER && !IsBot(a->GetGUID()))
                    l.engaged = true;
        }
        live->push_back(l);
        g_last_alive[b.entry] = l;

        // Keep the bots under its level out of its ground.
        for (Row const& r : b.avoid)
        {
            DeathHotspots::Instance().SetZone(ZoneKey(b.entry), b.map, l.x, l.y, r.radius, r.level_min);
            zones.push_back(b.entry);
            break;
        }

        // Tell the zone it is up: a free world bot near it, once a spawn (none near: try again next time).
        if (!b.announce.empty() && !g_announced[b.entry])
        {
            std::list<Player*> near;
            c->GetPlayerListInGrid(near, 200.f);
            for (Player* p : near)
            {
                if (!p || !IsBot(p->GetGUID()) || p->GetGroup() || p->GetLevel() < 50 || !p->IsAlive())
                    continue;
                if (Services::Owners().OwnerCharacter(BotId(p->GetGUID().GetCounter())))
                    continue;   // a companion: its owner speaks for the group
                Row const& r = b.announce[urand(0, uint32(b.announce.size()) - 1)];
                ::Playerbot::V2::ChannelChat::Post(BotId(p->GetGUID().GetCounter()), 1, r.note,
                                                   GameTime::GetGameTimeMS() + urand(2000, 8000));
                g_announced[b.entry] = true;
                TC_LOG_INFO("playerbot.v2", "[world_boss] {} announces {} ({}).", p->GetName(), c->GetName(), b.entry);
                break;
            }
        }
    }
    // The bosses no longer up (or no longer in the table): their zones go.
    for (uint32 e : g_zones)
        if (std::find(zones.begin(), zones.end(), e) == zones.end())
            DeathHotspots::Instance().ClearZone(ZoneKey(e));
    g_zones = std::move(zones);
    for (auto la = g_last_alive.begin(); la != g_last_alive.end();)   // a boss taken out of the table
        la = std::any_of(t->bosses.begin(), t->bosses.end(), [&](Boss const& b) { return b.entry == la->first; })
            ? std::next(la) : g_last_alive.erase(la);
    std::lock_guard<std::mutex> lock(g_mtx);
    g_live = std::move(live);
}

void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap)
{
    WorldBossVisitState& out = snap.world_boss;
    out.reset();
    if (!bot || !bot->IsInWorld() || !ai)
        return;
    auto t = Current();
    if (t->bosses.empty())
        return;
    auto live = CurrentLive();
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    bool const free_bot = !bot->GetGroup() && snap.owner_guid.IsEmpty() && !bot->GetMap()->Instanceable() && !bot->InBattleground();
    uint8 const level = bot->GetLevel();
    float const bx = bot->GetPositionX(), by = bot->GetPositionY(), bz = bot->GetPositionZ();
    auto find_live = [&](uint32 entry) -> Live const*
    {
        for (Live const& l : *live)
            if (l.entry == entry)
                return &l;
        return nullptr;
    };

    std::lock_guard<std::mutex> lock(g_bots_mtx);
    auto it = g_bots.find(low);
    if (it == g_bots.end())
    {
        if (!free_bot || live->empty())
            return;
        it = g_bots.emplace(low, BotVisit{}).first;
    }
    BotVisit& bv = it->second;
    auto const mt = ai->manual_travel();
    bool const ours = bv.entry && mt.set && std::fabs(mt.x - bv.wx) < 1.f && std::fabs(mt.y - bv.wy) < 1.f;

    // ---- A wait under way ----
    if (bv.entry)
    {
        Live const* l = find_live(bv.entry);
        bool end = !l || !free_bot || bot->GetMapId() != l->map;
        if (!end && !bv.linger_until && !Before(now, bv.travel_until))
            end = true;   // never got there
        if (!end && bv.linger_until && !Before(now, bv.linger_until))
            end = true;   // waited its while
        if (!end && mt.set && !ours)
            end = true;   // another goal took over
        if (end)
        {
            bv.done_until[bv.entry] = now + 6u * 3600u * 1000u;
            TC_LOG_INFO("playerbot.v2", "[world_boss] {} stops waiting by boss {} ({}).", bot->GetName(), bv.entry,
                        !l ? "it is dead or gone" : bv.linger_until ? "waited its while" : "did not get there");
            if (ours)
                ai->clear_manual_travel();
            bv.entry = 0;
            bv.linger_until = 0;
            return;
        }
        // There within 50 y: the builder lets the travel goal go at 50 y, idle:world_boss_watch walks the rest.
        if (!bv.linger_until && std::hypot(bx - bv.wx, by - bv.wy) <= 50.f && std::fabs(bz - bv.wz) < 30.f)
        {
            bv.linger_until = now + [&]
            {
                for (Boss const& b : t->bosses)
                    if (b.entry == bv.entry && !b.gather.empty())
                        return b.gather.front().linger_ms;
                return 30u * 60u * 1000u;
            }();
            if (ours)
                ai->clear_manual_travel();
        }
        out.valid = true;
        out.arrived = bv.linger_until != 0;
        out.engaged = l->engaged;
        out.entry = bv.entry;
        out.map = l->map;
        out.x = bv.wx;
        out.y = bv.wy;
        out.z = bv.wz;
        out.radius = bv.radius;
        out.boss = l->guid;
        out.bx = l->x;
        out.by = l->y;
        out.bz = l->z;
        return;
    }

    // ---- A new wait: a living boss near enough, a gather row for the bot's level, rolled once in 6 hours ----
    if (!free_bot || bot->IsInCombat() || !bot->IsAlive() || mt.set || snap.world_event.valid || snap.pvp_zone.hot_valid)
        return;
    for (Boss const& b : t->bosses)
    {
        Live const* l = find_live(b.entry);
        if (!l || l->map != bot->GetMapId() || b.gather.empty())
            continue;
        Row const& r = b.gather.front();
        if (level < r.level_min || level > r.level_max)
            continue;
        float const d = std::hypot(bx - l->x, by - l->y);
        if (d > float(r.value ? r.value : 1500) || d < r.radius)
            continue;   // too far to come, or already by it
        if (auto dn = bv.done_until.find(b.entry); dn != bv.done_until.end())
        {
            if (Before(now, dn->second))
                continue;
            bv.done_until.erase(dn);
        }
        if (Roll(low, r.id) >= r.share)
        {
            bv.done_until[b.entry] = now + 6u * 3600u * 1000u;   // not this bot, this time
            continue;
        }
        // The waiting place: `radius` yards from the boss, on the bot's side (well outside its reach).
        float const ux = (bx - l->x) / d, uy = (by - l->y) / d;
        bv.entry = b.entry;
        bv.wx = l->x + ux * r.radius;
        bv.wy = l->y + uy * r.radius;
        {
            float const gz = bot->GetMap()->GetHeight(bot->GetPhaseShift(), bv.wx, bv.wy, l->z + 30.f, true, 100.f);
            bv.wz = gz > INVALID_HEIGHT ? gz : l->z;   // the ground at the place, not the boss's height
        }
        bv.radius = 15.f;
        bv.travel_until = now + 25u * 60u * 1000u;
        bv.linger_until = 0;
        ai->set_manual_travel(l->map, bv.wx, bv.wy, bv.wz);
        TC_LOG_INFO("playerbot.v2", "[world_boss] {} lvl={} goes to wait by boss {} ({:.0f} y away).", bot->GetName(), uint32(level),
                    b.entry, d);
        out.valid = true;
        out.entry = b.entry;
        out.map = l->map;
        out.x = bv.wx;
        out.y = bv.wy;
        out.z = bv.wz;
        out.radius = bv.radius;
        out.boss = l->guid;
        out.bx = l->x;
        out.by = l->y;
        out.bz = l->z;
        out.engaged = l->engaged;
        return;
    }
}

} // namespace Playerbot::WorldBossTactics
