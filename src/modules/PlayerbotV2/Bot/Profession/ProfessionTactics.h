// ProfessionTactics - how a bot levels its crafting professions the way players do, worked out from the realm's own data (WoW
// Forever changed many classic recipes, so classic levelling guides do not fit), with hand overrides from the shared DB table
// playerbot_v2_profession_tactic (migration 0069).
//
// For every crafting profession the bot has, BuildState picks:
//   * the recipe to craft for skill: a known recipe that still gives skill (orange, else yellow, else green), preferring one whose
//     reagents are in the bags, then one whose missing reagents a vendor sells (cheapest), then any;
//   * the vendor reagents to buy for it: enough for the crafts left before it turns green (10 at most), within the bot's gold
//     after a reserve;
//   * a trip to a trainer of that profession: when the skill sits at its rank cap (75 / 150 / 225) or the bot knows nothing that
//     still gives skill, and a friendly trainer on its map teaches something it can learn now (the next rank, a recipe). The bot
//     travels there (the manual travel goal), walks the last yards and trains (idle:profession_trainer).
//
// Table rows (column `kind`):
//   prefer   spell `value` is the recipe to craft while the skill is in [from_skill, to_skill) (when known and not gray)
//   avoid    spell `value` is never crafted for skill (a transmute on a cooldown, a recipe with costly reagents)
//
// Bots with an owner and bots in a group plan no trips (they go where their group goes). The lookups are thread-safe; BuildState
// runs on the world thread with the snapshot and the rules read only the snapshot's ProfessionPlanState.

#pragma once

#include "Define.h"

#include <vector>

class Player;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct ProfessionPlanState
{
    struct Craft { uint16 skill = 0; uint32 spell = 0; };
    // vendor: the entry of a vendor in sight that stocks the item (decided on the world thread: game events change vendor lists),
    // 0 when none does.
    struct Buy   { uint32 item = 0; uint32 count = 0; uint32 vendor = 0; };
    std::vector<Craft> crafts;    // one per crafting profession that has a recipe to craft for skill
    std::vector<Buy>   buys;      // vendor reagents for those recipes
    // The trainer trip under way.
    bool   trip_valid = false;
    uint16 trip_skill = 0;
    uint32 trip_entry = 0;        // the trainer's creature entry
    float  trip_x = 0.f, trip_y = 0.f, trip_z = 0.f;

    void reset()
    {
        crafts.clear();
        buys.clear();
        trip_valid = false;
        trip_skill = 0;
        trip_entry = 0;
        trip_x = trip_y = trip_z = 0.f;
    }
};

namespace ProfessionTactics {

// Read playerbot_v2_profession_tactic and index the trainers and vendor reagents. World thread (start and `.playerbot reload`).
void Load();
std::size_t Count();
// An `avoid` row: never crafted for skill. Thread-safe.
bool IsAvoided(uint32 spell);

// Fill snap.profession_plan. WORLD THREAD ONLY. Call after the spellbook (known_recipes) is built.
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);

} // namespace ProfessionTactics

} // namespace Playerbot
