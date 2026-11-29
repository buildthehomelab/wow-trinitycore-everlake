// BotPings - the retail ping system (ping wheel, G key) for the bots.
//
// Two halves, each with its own realm switch (Playerbot.Ping.React / Playerbot.Ping.Send) and one per-player switch for both
// ("pings off" / "pings on", memory only):
//   * React: a player's group ping on a mob, a group member or the ground becomes an order for that player's bots
//     (Module::OnGroupPingUnit / OnGroupPingPoint). Warning on the ground in a dungeon or raid becomes a short-lived "bad ground"
//     zone the bots step out of (the snapshot builder reads WarningZonesNear into combat.ground_hazards).
//   * Send: once a second the world thread looks at the groups that have a real player in them and lets the bots ping for him:
//     the tank's Attack on the mob it pulls, a Threat on a mob loose on a bot that is not a tank, a healer's Warning on itself when
//     it runs low on mana. At most one bot ping per group per Playerbot.Ping.SendGapMs, and the group's "restrict pings" setting
//     counts for bots as it does for players.
//
// World thread, except WarningZonesNear (any thread, under its own lock).

#pragma once

#include "BotTypes.h"
#include "ObjectGuid.h"
#include <string>
#include <utility>
#include <vector>

class Group;
class Player;
class Unit;
struct Position;

namespace Playerbot {

struct GroundHazard;

namespace BotPings {

// PingSubjectType values (Group.h), kept here so this header needs no game header.
enum PingKind : uint8
{
    kPingAttack         = 0,
    kPingWarning        = 1,
    kPingAssist         = 2,
    kPingOnMyWay        = 3,
    kPingAlertThreat    = 4,
    kPingAlertNotThreat = 5,
};

// The player's own switch ("pings off"): on unless he turned it off since the last restart. Both halves read it.
bool PlayerWantsPings(uint32 account_id);

// "pings on" / "pings off" / bare "pings" (says which): stored for the sender's account and answered once. False for any other line.
bool ApplyPingsOrder(Player* sender, std::string const& line, char const* via);

// React half. Called from Module::OnGroupPingUnit / OnGroupPingPoint after the realm and player switches were checked.
// Returns true when the ping was used.
bool ReactToUnitPing(Player* sender, Group* group, Unit* target, uint8 type);
bool ReactToPointPing(Player* sender, Group* group, Position const& point, uint8 type);

// Warning zones on the ground near (x, y, z) for the bots of `group_low` on that map instance, as ground hazards, with the
// squared distance from (x, y, z). Any thread.
void WarningZonesNear(uint64 group_low, uint32 map_id, uint32 instance_id, float x, float y, float z, float range,
                      std::vector<std::pair<float, GroundHazard>>& out);

// World thread, about once a second: ends the short heal focuses and lets the bots send their pings.
void Tick(uint32 now_ms);

} // namespace BotPings
} // namespace Playerbot
