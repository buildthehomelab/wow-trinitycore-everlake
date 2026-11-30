// OutdoorEliteTactics - how the world bots treat the elites of the open world, from the shared DB table
// playerbot_v2_outdoor_elite_tactic (migration 0087), changed without a rebuild (`.playerbot reload`). A free world bot never opens on
// an elite by itself (Bot/ShareMobs.h LeaveElite); this is what a player does about them.
//
// Rows (column `kind`):
//   area      an elite camp or ruin (Stromgarde, Jintha'Alor, the Dragonmaw ruins of the Wetlands...): within `radius` yards of
//             (map, x, y) a bot alone under level `level_min` keeps out - it leaves (idle:leave_death_hotspot) and gives up the quest
//             objectives in there (Bot/DeathHotspots.h zones). A bot in a group goes in: a party is what the place is for.
//   wanderer  an elite that walks a route or roams (Mor'Ladim, Fozruk, the giants of Feralas and Desolace), creature `entry`: a bot
//             alone under level `level_min` that it comes within `radius` yards of steps out of its way (idle:outdoor_elite_dodge).
//   group     a named elite a few players kill together (Hogger, the quest elites), creature `entry`: `share` percent of the free
//             world bots of [level_min, level_max] within `value` yards (600 when 0) go and wait `radius` yards from it for up to
//             `linger_min` minutes (idle:outdoor_elite_wait). Once `size` of them are there they pull it together
//             (idle:outdoor_elite_pull); while they are fewer, one asks for more in General with `note` ({need} = how many are still
//             wanted), at most every 10 minutes. A real player within 60 yards of it, or fighting it, keeps the pull his: the bots
//             then help him once he is fighting it.
//   rare      a rare or rare elite, creature `entry` (migration 0088). When it is seen up, a free world bot within 60 yards that
//             it is an enemy to says so in General, once a spawn (`note` before a '|', else one of the usual lines; {name} and
//             {area} are filled in). For 10 minutes after that it is left to the players. Then it is hunted as a group row is:
//             `share` percent of the bots of [level_min, level_max] go, `size` of them pull it (1 for a plain rare: a bot alone
//             takes it), and the call for more is `note` after the '|' (or the usual words). `share` 0 = only the callout (the
//             tameable beasts: a hunter comes to tame them). A rare elite is also stepped away from, as a wanderer, by a bot alone
//             of level_max or under that is not hunting it. A bot leaves a rare of its own side alone.
// A bot with an owner, in a group, in an instance or a battleground does none of it (a player's companions do as their owner does).

#pragma once

#include "Define.h"
#include "ObjectGuid.h"

class Player;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct OutdoorEliteState
{
    // A roaming elite close by: the place to step to (idle:outdoor_elite_dodge).
    bool   dodge = false;
    float  dx = 0.f, dy = 0.f, dz = 0.f;
    uint32 dodge_entry = 0;
    // The group elite the bot waits by (or goes to).
    bool   valid = false;
    bool   arrived = false;
    bool   pull = false;            // enough bots are there: pull it now
    bool   engaged = false;         // a real player is fighting it: help him
    uint32 entry = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 0.f;   // the place to wait
    ObjectGuid elite;
    float  ex = 0.f, ey = 0.f, ez = 0.f;              // the elite

    void reset() { *this = OutdoorEliteState{}; }
};

namespace OutdoorEliteTactics {

// Read playerbot_v2_outdoor_elite_tactic, find the elites' spawns and set the area zones. World thread (start and `.playerbot reload`).
void Load();
std::size_t Count();
// Look at the roaming and group elites (alive, where, who fights them), decide the pulls and post the calls for more. World thread,
// between the map updates (Module::OnWorldUpdate).
void Tick(uint32 now_ms);
// Fill snap.outdoor_elite. From the snapshot build (sets the bot's travel goal for a group elite).
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);

} // namespace OutdoorEliteTactics

} // namespace Playerbot
