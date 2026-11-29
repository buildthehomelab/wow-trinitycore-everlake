// QueueTactics - see QueueTactics.h.

#include "QueueTactics.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "StringFormat.h"

#include <map>
#include <memory>
#include <mutex>
#include <string>

namespace Playerbot::V2::Fleet::QueueTactics {

namespace {

struct Table
{
    std::map<uint32, uint32> bg_healers;     // bg type (0 = any) -> healers per side
    std::map<uint32, uint32> bg_weight;      // bg type -> weight
    uint32 premade_healers = 0;
    std::map<uint32, uint32> arena_healers;  // team size (0 = any) -> healers
    std::map<std::string, std::vector<uint8>> lfg_classes;   // "tank" / "healer" / "dps" -> classes
    std::map<std::string, std::vector<std::pair<uint32, uint32>>> guild;   // kind -> (target, lowest level)
    std::size_t rows = 0;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();

std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}

uint32 Lookup(std::map<uint32, uint32> const& m, uint32 key, uint32 fallback)
{
    if (auto it = m.find(key); it != m.end())
        return it->second;
    if (auto it = m.find(0); it != m.end())
        return it->second;
    return fallback;
}

} // namespace

void Load()
{
    auto t = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT queue, target, kind, value FROM `{}`.playerbot_v2_queue_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            std::string const queue = f[0].GetString();
            uint32 const target = f[1].GetUInt32();
            std::string const kind = f[2].GetString();
            uint32 const value = f[3].GetUInt32();
            bool ok = true;
            if (queue == "bg" && kind == "healers")
                t->bg_healers[target] = value;
            else if (queue == "bg" && kind == "weight")
                t->bg_weight[target] = value;
            else if (queue == "bg" && kind == "premade_healers")
                t->premade_healers = value;
            else if (queue == "arena" && kind == "healers")
                t->arena_healers[target] = value;
            else if (queue == "lfg" && (kind == "tank_class" || kind == "healer_class" || kind == "dps_class") && value >= 1 && value <= 11)
                t->lfg_classes[kind.substr(0, kind.size() - 6)].push_back(uint8(value));
            else if (queue == "guild" && (kind == "dungeon_night" || kind == "bg_night" || kind == "raid_night") && target)
                t->guild[kind].push_back({ target, value });
            else
                ok = false;
            if (!ok)
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] queue tactic: '{}' / {} / '{}' / {} is not understood, row skipped.",
                    queue, target, kind, value);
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
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} queue tactic row(s) for the bots.", n);
}

std::size_t Count() { return Current()->rows; }

uint32 BgHealers(uint32 bg_type) { auto t = Current(); return Lookup(t->bg_healers, bg_type, 0); }
bool   BgJoins(uint32 bg_type)   { auto t = Current(); return Lookup(t->bg_weight, bg_type, 1) != 0; }
uint32 BgPremadeHealers()        { return Current()->premade_healers; }
uint32 ArenaHealers(uint32 size) { auto t = Current(); return Lookup(t->arena_healers, size, 0); }

std::vector<uint8> LfgClasses(char const* role)
{
    auto t = Current();
    auto it = t->lfg_classes.find(role);
    return it == t->lfg_classes.end() ? std::vector<uint8>{} : it->second;
}

std::vector<uint32> GuildPicks(char const* kind, uint32 level)
{
    auto t = Current();
    std::vector<uint32> out;
    if (auto it = t->guild.find(kind); it != t->guild.end())
        for (auto const& [target, min_level] : it->second)
            if (level >= min_level)
                out.push_back(target);
    return out;
}

bool HasGuildRows(char const* kind)
{
    auto t = Current();
    auto it = t->guild.find(kind);
    return it != t->guild.end() && !it->second.empty();
}

} // namespace Playerbot::V2::Fleet::QueueTactics
