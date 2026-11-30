// WorldBossTactics - what the world bots do while a world boss is up (Azuregos, Lord Kazzak, the four Dragons of Nightmare), from
// the shared DB table playerbot_v2_world_boss_tactic (migration 0086), changed without a rebuild (`.playerbot reload`). The fight
// itself is the raid rules' (Bot/Raid/RaidEncounterData_WORLD.cpp); this is what players do around it.
//
// Rows (column `kind`; `entry` is the boss's creature entry, found by its spawn):
//   avoid     while the boss lives, bots under level `level_min` keep out of `radius` yards around it: they leave
//             (idle:leave_death_hotspot) and give up quest objectives in there (Bot/DeathHotspots.h zones). The rows use 61: every
//             bot, but the ones waiting by it (gather), since a bot that walks in pulls it.
//   announce  when the boss is seen up, a free world bot of level 50 or more near it says `note` in General, once a spawn.
//   gather    `share` percent of the free world bots of [level_min, level_max] within `value` yards of the living boss (1500 when 0)
//             go and wait `radius` yards from it for `linger_min` minutes (idle:world_boss_watch), and join the fight once a real
//             player is fighting it (idle:world_boss_join). Bots never pull it: the kill and the loot stay the players'.
// A bot with an owner, in a group or in an instance does none of it (a player's companions fight the boss with their owner).

#pragma once

#include "Define.h"
#include "ObjectGuid.h"

class Player;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct WorldBossVisitState
{
    bool   valid = false;       // waiting by (or on its way to) a living world boss
    bool   arrived = false;
    bool   engaged = false;     // a real player is fighting it: idle:world_boss_join
    uint32 entry = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 0.f;   // the place to wait
    ObjectGuid boss;
    float  bx = 0.f, by = 0.f, bz = 0.f;              // the boss

    void reset() { *this = WorldBossVisitState{}; }
};

namespace WorldBossTactics {

// Read playerbot_v2_world_boss_tactic and find the bosses' spawns. World thread (start and `.playerbot reload`).
void Load();
std::size_t Count();
// Look at the bosses (alive, where, who fights them), set the avoid zones and make the announcements. World thread, between the map
// updates (Module::OnWorldUpdate).
void Tick(uint32 now_ms);
// Fill snap.world_boss. From the snapshot build (sets the bot's travel goal for a gather).
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);

} // namespace WorldBossTactics

} // namespace Playerbot
