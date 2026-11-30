// WorldEventTactics - what the bots do during the world events (Darkmoon Faire, Lunar Festival, Midsummer, Winter Veil, Hallow's
// End, Harvest Festival, the Stranglethorn Fishing Extravaganza, the battleground Call to Arms weekends), from the shared DB table
// playerbot_v2_world_event_tactic (migration 0072), changed without a rebuild (`.playerbot reload`).
//
// Rows (column `kind`):
//   visit         while game event `event_id` runs, `share` percent of the free world bots of [level_min, level_max] (and of
//                 `team`: 0 both, 1 Alliance, 2 Horde) travel to (map, x, y, z), stay within `radius` for `linger_min` minutes
//                 (idle:world_event_linger; the event's quests and vendors are taken there by the usual rules), then go back to
//                 their own levelling. Each bot goes at most once an occurrence, and only one event at a time.
//   call_to_arms  while game event `event_id` runs, bots joining battlegrounds on their own prefer battleground `value`
//                 (a BattlemasterList id).
// A bot with an owner, in a group, in an instance or on another trip (a profession trainer, an admin's goto) does not go.

#pragma once

#include "Define.h"

class Player;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct WorldEventVisitState
{
    bool   valid = false;     // the bot is at (or on its way to) an event
    uint16 event_id = 0;
    uint32 map = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 0.f;
    bool   arrived = false;   // within the radius: idle:world_event_linger holds it there

    void reset() { *this = WorldEventVisitState{}; }
};

namespace WorldEventTactics {

void Load();
std::size_t Count();

// Fill snap.world_event. From the snapshot build (reads the live bot and the active game events, sets the bot's travel goal).
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);

// A Call to Arms for battleground `bg_type` runs now.
bool CallToArms(uint32 bg_type);

} // namespace WorldEventTactics

} // namespace Playerbot
