// FishingTactics - the world bots go fishing, from the shared DB table playerbot_v2_fishing_tactic (migration 0090), changed without a
// rebuild (`.playerbot reload`).
//
// Rows (column `kind`):
//   zone   the fishing of one zone: `share` percent of the free bots of [level_min, level_max] in zone `zone` with enough Fishing skill
//          for its water (the area's level in skill_fishing_base_level + `value`, so it lands `value` + 5 of 100 casts or more) go fishing for up to `linger_min` minutes of every 6
//          hours. The place is within `radius` yards of the bot: the nearest fishing pool that is up (gameobject type 25, whichever
//          the world spawns), else plain water by a pool's spawn point or a `shore` row.
//   shore  places by plain water: the spawns of the creatures whose title is `note` ("Fishing Trainer"), else those of creature
//          `value`, else (map, x, y, z). The bot looks for the water's edge within `radius` yards of one. Any zone row uses them.
// The bot walks to the water's edge (idle:fishing), takes its fishing pole in hand, casts, waits for the bite, clicks the bobber and takes
// the catch, as a player does: the core decides the catch, the skill and the loot. Its own weapon comes back when it stops: in a fight,
// when its bags fill, its time is over or another goal takes over. A pool a real player stands by is his.
// A bot with an owner, in a group, in an instance or a battleground does none of it.

#pragma once

#include "Define.h"

class Player;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct FishingTripState
{
    bool   valid = false;
    bool   pole_out = false;         // it holds its fishing pole: no gear rule takes it out of its hand
    bool   arrived = false;          // within walking reach: idle:fishing walks the last yards
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f;   // where it stands

    void reset() { *this = FishingTripState{}; }
};

namespace FishingTactics {

// How near its place the bot must stand to cast.
constexpr float kStandReach = 2.5f;

// Read playerbot_v2_fishing_tactic and find the pools' spawns. World thread (start and `.playerbot reload`).
void Load();
std::size_t Count();
// Pick the places and fish. World thread, between the map updates (Module::OnWorldUpdate), every second: a bite lasts a few.
void Tick(uint32 now_ms);
// Fill snap.fishing_trip. From the snapshot build (sets the bot's travel goal).
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);
// The bot holds its fishing pole (no gear rule may take it out of its hand).
bool HoldsPole(uint64 bot_low);

} // namespace FishingTactics

} // namespace Playerbot
