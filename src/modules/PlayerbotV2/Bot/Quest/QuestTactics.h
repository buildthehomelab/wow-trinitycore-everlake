// QuestTactics - per-quest instructions for the bots, from the shared DB table playerbot_v2_quest_tactic (migration 0068), plus the
// escort NPC a bot is walking with.
//
// What a row can say (column `kind`):
//   skip        no bot takes the quest, and a bot holding it never works on it
//   group       a bot alone does not take it (an elite camp, a named elite): a bot in a group does, so companions do it with their
//               player. Quests the data marks Group (QuestInfoID 1) or Raid (62) count as `group` without a row
//   solo        the opposite: a Group-marked quest a bot can do alone after all
//   kill_first  creature entry `value` is attacked first among the mobs fighting the bot while it holds the quest (the healer or
//               the caster of a camp)
//   use_at_hp   use item `value` on creature entry `value2` once that creature is at `pct` percent health or less (weaken it,
//               then use the item), in the fight
//   note        `note` is something the bot knows about the quest and says in chat when asked
//
// Escorts need no row: a friendly NPC whose escort script (EscortAI or a SmartAI escort) runs for the bot or a member of its group,
// and that gives or takes a quest the bot holds unfinished, is the bot's escort: the bot walks with it and fights what attacks it.
// One that has not moved for 3 minutes out of combat is left for 10.
//
// The table is read at start and by `.playerbot reload`. The lookups are thread-safe. BuildState runs on the world thread with
// the snapshot; the rules read only the snapshot's QuestTacticState.

#pragma once

#include "Define.h"
#include "ObjectGuid.h"

#include <string>
#include <vector>

class Player;
class Quest;

namespace Playerbot {

struct BotSnapshot;
class BotAI;

struct QuestUseAtHp
{
    uint32 quest_id = 0;
    uint32 item     = 0;
    uint32 target   = 0;   // creature entry
    uint8  pct      = 0;
};

struct QuestTacticState
{
    // kill_first entries of the quests in the bot's log that are not complete, in row order, no duplicates.
    std::vector<uint32>       kill_first;
    // use_at_hp rows of those quests whose item is in the bot's bags.
    std::vector<QuestUseAtHp> use_at_hp;
    // The escort the bot walks with (valid only while its escort runs for the bot or its group).
    bool       escort_valid = false;
    ObjectGuid escort;
    uint32     escort_entry = 0;
    float      escort_x = 0.f, escort_y = 0.f, escort_z = 0.f;
    bool       escort_moving = false;
    bool       escort_in_combat = false;

    void reset()
    {
        kill_first.clear();
        use_at_hp.clear();
        escort_valid = false;
        escort = ObjectGuid::Empty;
        escort_entry = 0;
        escort_x = escort_y = escort_z = 0.f;
        escort_moving = false;
        escort_in_combat = false;
    }
};

namespace QuestTactics {

// Read playerbot_v2_quest_tactic. World thread (start and `.playerbot reload`).
void Load();
std::size_t Count();

// A `skip` row.
bool Skipped(uint32 quest_id);
// The quest needs a group (a `group` row, or the data marks it Group / Raid and there is no `solo` row).
bool NeedsGroup(Quest const* q);
// NeedsGroup and the bot has no group: a solo bot leaves it.
bool SoloBotLeaves(Player const* p, Quest const* q);
// The `note` row of a quest, or an empty string.
std::string NoteFor(uint32 quest_id);

// Fill snap.quest_tactics. WORLD THREAD ONLY (reads the live bot, its group and the escort creature). Call after the quest log,
// the inventory and the nearby units are built.
void BuildState(Player* bot, BotAI* ai, BotSnapshot& snap);

} // namespace QuestTactics

} // namespace Playerbot
