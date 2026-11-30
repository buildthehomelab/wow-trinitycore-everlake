// QueueTactics - how the bots queue for battlegrounds, arenas and the dungeon finder, from the shared DB table
// playerbot_v2_queue_tactic (migration 0071), so the mix can be changed without a rebuild (`.playerbot reload`).
//
// Rows (columns queue / target / kind / value):
//   bg     <bg type, 0 = any>   healers      healer places per side when a player's battleground is filled (the online healer
//                                            bots go there; the rest of the places stay damage)
//   bg     <bg type>            weight       0 = bots never queue it on their own (ambient join / seeded matches); 1 = they do
//   bg     0                    premade_healers  healers in the 5-bot premade formed beside a player's queue
//   arena  <team size, 0 = any> healers      healers in a bot arena team
//   lfg    0                    tank_class / healer_class / dps_class   a class the dungeon finder may add for that role (several
//                                            rows: one is picked at random among those the player's faction can be)
//   guild  <activity / bg / map> dungeon_night / bg_night / raid_night   what a bot guild's event night goes to; value = the
//                                            lowest level (one of the rows a member's level allows is picked at random)
// Missing rows keep the old behaviour (no healer places, every battleground joined, Warrior tank, Priest healer).

#pragma once

#include "Define.h"

#include <vector>

namespace Playerbot::V2::Fleet::QueueTactics {

void Load();
std::size_t Count();

uint32 BgHealers(uint32 bg_type);
bool   BgJoins(uint32 bg_type);          // weight != 0
uint32 BgPremadeHealers();
uint32 ArenaHealers(uint32 team_size);
// The classes rows name for an LFG role ("tank", "healer", "dps"); empty = the built-in pick.
std::vector<uint8> LfgClasses(char const* role);

// Guild events (queue = guild, kind = dungeon_night / bg_night / raid_night, target = Group Finder activity / BattlemasterList id /
// raid map, value = the lowest level it is for): the rows of `kind` a bot of `level` may take; empty = no row (the built-in pick).
std::vector<uint32> GuildPicks(char const* kind, uint32 level);
// Any guild row of `kind` at all (a dungeon night limited to the listed dungeons).
bool HasGuildRows(char const* kind);

} // namespace Playerbot::V2::Fleet::QueueTactics
