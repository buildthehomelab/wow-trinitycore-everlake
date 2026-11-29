-- Migration: 0068_quest_tactics
-- Date:    2026-11-29
-- Purpose: Per-quest tactics for the bots, kept in the shared DB so they can be added or changed without a rebuild
--          (`.playerbot reload` reads them). Bot/Quest/QuestTactics.h loads the table.
--
--          playerbot_v2_quest_tactic
--            quest_id the quest
--            kind     what the row says:
--                       skip        no bot takes the quest, and a bot holding it drops it
--                       group       a bot alone does not take it and drops it (an elite camp, a named elite): a bot in a group
--                                   does, so companions do it with their player. Quests the quest data marks Group
--                                   (QuestInfoID 1) or Raid (62) count as `group` without a row
--                       solo        a Group-marked quest a bot can do alone after all
--                       kill_first  creature entry `value` is attacked first among the mobs fighting the bot, its group or its
--                                   escort while the bot holds the quest (out in the world: dungeons keep 0066's kill order)
--                       use_at_hp   use item `value` on creature entry `value2` once it is at `pct` percent health or less, in
--                                   the fight (weaken it, then use the item)
--                       note        `note` is what the bot knows about the quest, said in chat when a player asks
--            value value2 pct   see the kinds (0 when unused)
--            note     the note text (note rows only)
--            enabled  0 = leave the row out without deleting it
--            comment  for people reading the table
--
--          Escort quests need no row: a friendly NPC whose escort script runs for the bot or its group is walked with and
--          defended (idle:quest_escort, combat:quest_escort_defend).
--          `kind` is matched exactly (lower case): a row with an unknown kind, a missing quest, creature or item is logged and
--          skipped.
--
--          Rows here: kill_first for the healers of classic quest camps. For every classic kill quest, the PTR world's spawns
--          (2026-11-29) of the same faction within 25 y (10 y in height) of the quest's targets, at least two of them, whose
--          combat script (smart_scripts) casts a heal: Healing Wave, Heal, Healing Touch or a Healing Ward. Casters that only
--          deal damage were left out (Deadwood Shaman, Kurzen Witch Doctor, the Forever Redridge Mystic).
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_quest_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_quest_tactic (
    id       INT UNSIGNED     NOT NULL AUTO_INCREMENT,
    quest_id INT UNSIGNED     NOT NULL,
    kind     VARCHAR(16)      NOT NULL,
    value    INT UNSIGNED     NOT NULL DEFAULT 0,
    value2   INT UNSIGNED     NOT NULL DEFAULT 0,
    pct      TINYINT UNSIGNED NOT NULL DEFAULT 0,
    note     TEXT             NULL,
    enabled  TINYINT UNSIGNED NOT NULL DEFAULT 1,
    comment  VARCHAR(255)     NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_quest_kind_value (quest_id, kind, value, value2),
    KEY idx_quest (quest_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_quest_tactic (quest_id, kind, value, value2, pct, note, comment) VALUES
(95118, 'kill_first', 255898, 0, 0, '', 'Saltwater Savages: Murloc Oracle heals the camp (Healing Wave): killed first'),
(97386, 'kill_first', 679, 0, 0, '', 'The Offense of Grom''gol: Mosh''Ogg Shaman heals the camp (Healing Ward): killed first'),
(124, 'kill_first', 430, 0, 0, '', 'A Baying of Gnolls: Redridge Mystic heals the camp (Healing Wave): killed first'),
(152, 'kill_first', 456, 0, 0, '', 'The Coast Isn''t Clear: Murloc Minor Oracle heals the camp (Healing Wave): killed first'),
(203, 'kill_first', 940, 0, 0, '', 'The Second Rebellion: Kurzen Medicine Man heals the camp (Heal): killed first'),
(216, 'kill_first', 3924, 0, 0, '', 'Between a Rock and a Thistlefur: Thistlefur Shaman heals the camp (Healing Wave): killed first'),
(217, 'kill_first', 1197, 0, 0, '', 'In Defense of the King''s Lands: Stonesplinter Shaman heals the camp (Healing Wave): killed first'),
(237, 'kill_first', 1197, 0, 0, '', 'In Defense of the King''s Lands: Stonesplinter Shaman heals the camp (Healing Wave): killed first'),
(255, 'kill_first', 1183, 0, 0, '', 'Mercenaries: Mo''grosh Mystic heals the camp (Healing Wave): killed first'),
(263, 'kill_first', 1197, 0, 0, '', 'In Defense of the King''s Lands: Stonesplinter Shaman heals the camp (Healing Wave): killed first'),
(323, 'kill_first', 787, 0, 0, '', 'Proving Your Worth: Skeletal Healer heals the camp (Heal): killed first'),
(541, 'kill_first', 2346, 0, 0, '', 'Battle of Hillsbrad: Dun Garok Priest heals the camp (Heal): killed first'),
(586, 'kill_first', 670, 0, 0, '', 'Speaking with Gan''zulah: Skullsplitter Witch Doctor heals the camp (Healing Ward): killed first'),
(586, 'kill_first', 780, 0, 0, '', 'Speaking with Gan''zulah: Skullsplitter Mystic heals the camp (Healing Wave): killed first'),
(677, 'kill_first', 2555, 0, 0, '', 'Call to Arms: Witherbark Witch Doctor heals the camp (Healing Ward): killed first'),
(679, 'kill_first', 2570, 0, 0, '', 'Call to Arms: Boulderfist Shaman heals the camp (Healing Wave): killed first'),
(739, 'kill_first', 2894, 0, 0, '', 'Murdaloc: Stonevault Shaman heals the camp (Healing Ward): killed first'),
(872, 'kill_first', 3271, 0, 0, '', 'The Disruption Ends: Razormane Mystic heals the camp (Healing Wave): killed first'),
(1426, 'kill_first', 752, 0, 0, '', 'Threat From the Sea: Marsh Oracle heals the camp (Healing Wave): killed first'),
(1428, 'kill_first', 752, 0, 0, '', 'Continued Threat: Marsh Oracle heals the camp (Healing Wave): killed first'),
(2863, 'kill_first', 5254, 0, 0, '', 'Alpha Strike: Woodpaw Mystic heals the camp (Healing Wave): killed first'),
(2970, 'kill_first', 7727, 0, 0, '', 'Doling Justice: Grimtotem Shaman heals the camp (Healing Wave): killed first'),
(5082, 'kill_first', 7439, 0, 0, '', 'Threat of the Winterfall: Winterfall Shaman heals the camp (Healing Touch): killed first'),
(5201, 'kill_first', 7439, 0, 0, '', 'Winterfall Intrusion: Winterfall Shaman heals the camp (Healing Touch): killed first'),
(6143, 'kill_first', 4718, 0, 0, '', 'Other Fish to Fry: Slitherblade Oracle heals the camp (Healing Ward): killed first'),
(6241, 'kill_first', 7439, 0, 0, '', 'Winterfall Activity: Winterfall Shaman heals the camp (Healing Touch): killed first'),
(7844, 'kill_first', 4467, 0, 0, '', 'Cannibalistic Cousins: Vilebranch Soothsayer heals the camp (Healing Wave): killed first'),
(8464, 'kill_first', 7439, 0, 0, '', 'Winterfall Activity: Winterfall Shaman heals the camp (Healing Touch): killed first');
