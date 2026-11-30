// PvpZoneTactics - what the world bots do in the zones where players fight each other (Hillsbrad's Tarren Mill and Southshore,
// Stranglethorn, Arathi, the Hinterlands, the Badlands, Silithus), from the shared DB table playerbot_v2_pvp_zone_tactic
// (migration 0085), changed without a rebuild (`.playerbot reload`). It adds to the world PvP of the bots (Fleet/WorldPvp.h: who
// keeps the flag on, who starts fights).
//
// Rows (column `kind`; `zone` is the AreaTable zone the row is for, `team` 0 both, 1 Alliance, 2 Horde):
//   attack_pct  in this zone a hunter attacks an enemy it sees with `value` percent a roll (Playerbot.World.Pvp.AttackPct
//               elsewhere): the contested zones are where players look for fights.
//   hotspot     `share` percent of the hunters of `team` and [level_min, level_max] who are in the zone go to (map, x, y, z) once
//               every `value` minutes (120 when 0), stay within `radius` for `linger_min` minutes (idle:pvp_hotspot_linger)
//               and fight the enemies they meet there (idle:world_pvp_ambush): a raid on the enemy town, a quest camp both
//               factions use. Only on a PvP or free-for-all realm (no hunters elsewhere).
//   defend      a town of `team` at (map, x, y, z) within `radius`: a free world bot of that team standing in it attacks an enemy
//               player there who is fighting one of its own (a guard, a quest giver, a player) - idle:pvp_zone_defend.
//   silithyst   Silithus (the outdoor PvP script outdoorpvp_si): `share` percent of the free world bots of `team` and level
//               level_min or more who are in the zone gather Silithyst from the geysers (and the mounds a carrier dropped) for
//               `linger_min` minutes every 6 hours, and carry it to their team's turn-in, area trigger `value`
//               (idle:silithyst). Any bot carrying Silithyst takes it home.
//   note        `note` is said to the chat model of a bot in the zone (what a player knows about fighting there).
// A bot with an owner, in a group or in an instance does none of it. Hotspots, town defence and Silithyst gathering only run with
// world PvP on (Playerbot.World.Pvp.Enable on a PvP or free-for-all realm); a bot carrying Silithyst always takes it home.

#pragma once

#include "Define.h"
#include "ObjectGuid.h"

#include <string>

class Player;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct PvpZoneState
{
    // The hotspot the bot is at (or on its way to).
    bool   hot_valid = false;
    bool   hot_arrived = false;
    uint32 hot_id = 0;           // the row id
    uint32 hot_map = 0;
    float  hot_x = 0.f, hot_y = 0.f, hot_z = 0.f, hot_radius = 0.f;
    // The friendly town the bot stands in (a defend row).
    bool   def_valid = false;
    float  def_x = 0.f, def_y = 0.f, def_z = 0.f, def_radius = 0.f;
    // Silithus.
    bool   sil_carrying = false;          // has the Silithyst aura: take it to the turn-in
    bool   sil_gatherer = false;          // gathers now
    uint32 sil_trigger = 0;               // the team's turn-in area trigger
    float  sil_tx = 0.f, sil_ty = 0.f, sil_tz = 0.f;
    float  sil_tr = 0.f;                  // its radius (a box: half its smaller side)
    ObjectGuid sil_go;                    // a geyser or mound in sight, ready to use
    float  sil_gx = 0.f, sil_gy = 0.f, sil_gz = 0.f;
    bool   sil_seek = false;              // no geyser in sight: walk to the next geyser spawn
    float  sil_sx = 0.f, sil_sy = 0.f, sil_sz = 0.f;

    void reset() { *this = PvpZoneState{}; }
};

namespace PvpZoneTactics {

// Read playerbot_v2_pvp_zone_tactic and index the Silithyst geyser spawns. World thread (start and `.playerbot reload`).
void Load();
std::size_t Count();
// The attack_pct row of the zone, 0 when none. Thread-safe.
uint32 AttackPct(uint32 zone);
// The note rows of the zone, joined; empty when none. Thread-safe.
std::string NoteFor(uint32 zone);

// Fill snap.pvp_zone. From the snapshot build (reads the live bot and the objects near it, sets the bot's travel goal for a hotspot).
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);

} // namespace PvpZoneTactics

} // namespace Playerbot
