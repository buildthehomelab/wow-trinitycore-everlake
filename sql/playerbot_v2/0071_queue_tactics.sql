-- Migration: 0071_queue_tactics
-- Date:    2026-11-29
-- Purpose: How the bots queue for battlegrounds, arenas and the dungeon finder, kept in the shared DB so the mix can be changed
--          without a rebuild (`.playerbot reload`). Fleet/QueueTactics.h loads the table.
--
--          playerbot_v2_queue_tactic
--            queue    bg / arena / lfg
--            target   guild: see the guild kinds below
--                     bg: the BattlemasterList id (2 Warsong Gulch, 3 Arathi Basin, 1 Alterac Valley, 1157 Darkspear Islands),
--                         0 = any battleground
--                     arena: the team size (2, 3, 5), 0 = any
--                     lfg: 0 (the same mix for every dungeon)
--            kind     bg healers          healer places per side when a battleground is filled: online bots already in a
--                                         healing spec take them (nobody is respecced for one), the rest stay damage. New bots
--                                         made for the fill are damage dealers (making healers can stall a side)
--                     bg weight           0 = bots never queue the battleground on their own (ambient join and seeded matches),
--                                         anything else = they do (the default without a row)
--                     bg premade_healers  healers in the 5-bot premade formed beside a player's battleground queue
--                     arena healers       healers in a bot arena team
--                     lfg tank_class / healer_class / dps_class   a class (1 Warrior, 2 Paladin, 3 Hunter, 4 Rogue, 5 Priest,
--                                         7 Shaman, 8 Mage, 9 Warlock, 11 Druid) the dungeon finder adds for the role: one row
--                                         picked at random among the classes a race of the player's faction can be on this realm
--                     guild dungeon_night / bg_night / raid_night   what a bot guild's event night goes to (Fleet/BotGuildEvent.h):
--                                         target = the Group Finder activity id (x 256, Playerbot.Lfg.BotGroups.Activities) /
--                                         the BattlemasterList id / the raid's map, value = the lowest level it is for. One of the
--                                         rows the leader's level allows is picked. No dungeon_night row: any dungeon the members fit
--            value    the count, the weight or the class
--            enabled  0 = leave the row out without deleting it
--            comment  for people reading the table
--
--          Rows here: two healers a side in Warsong Gulch, three in Arathi Basin and Darkspear Islands, six in Alterac Valley,
--          as pick-up groups of the time ran them. A healer in the premade, in 2v2 and 3v3 teams, two in 5v5. The dungeon finder
--          adds a Warrior or Druid tank, a Priest, Druid, Paladin or Shaman healer, and a Mage, Rogue, Hunter, Warlock or Warrior
--          for damage (before: always a Warrior and a Priest). Guild nights: battleground night in any of the four the leader's
--          level allows (before: always Warsong Gulch), raid night at Molten Core's door (before: Icecrown Citadel's), and dungeon
--          night listed in the Group Finder for players to join (before: a retail dungeon finder queue the classic client has not).
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_queue_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_queue_tactic (
    id       INT UNSIGNED     NOT NULL AUTO_INCREMENT,
    queue    VARCHAR(8)       NOT NULL,
    target   INT UNSIGNED     NOT NULL DEFAULT 0,
    kind     VARCHAR(24)      NOT NULL,
    value    INT UNSIGNED     NOT NULL DEFAULT 0,
    enabled  TINYINT UNSIGNED NOT NULL DEFAULT 1,
    comment  VARCHAR(255)     NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_queue_target_kind_value (queue, target, kind, value)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_queue_tactic (queue, target, kind, value, comment) VALUES
('bg',    2,    'healers',         2,  'Warsong Gulch, 10 a side: two healers'),
('bg',    3,    'healers',         3,  'Arathi Basin, 15 a side: three healers'),
('bg',    1157, 'healers',         3,  'Darkspear Islands, 15 a side: three healers'),
('bg',    1,    'healers',         6,  'Alterac Valley, 40 a side: six healers'),
('bg',    0,    'premade_healers', 1,  'the premade beside a player brings a healer'),
('arena', 2,    'healers',         1,  '2v2: a healer and a damage dealer'),
('arena', 3,    'healers',         1,  '3v3: a healer and two damage dealers'),
('arena', 5,    'healers',         2,  '5v5: two healers'),
('lfg',   0,    'tank_class',      1,  'Warrior tank'),
('lfg',   0,    'tank_class',      11, 'Druid tank (Bear Form)'),
('lfg',   0,    'healer_class',    5,  'Priest healer'),
('lfg',   0,    'healer_class',    11, 'Druid healer'),
('lfg',   0,    'healer_class',    2,  'Paladin healer (for a faction with a Paladin race)'),
('lfg',   0,    'healer_class',    7,  'Shaman healer (for a faction with a Shaman race)'),
('lfg',   0,    'dps_class',       8,  'Mage'),
('lfg',   0,    'dps_class',       4,  'Rogue'),
('lfg',   0,    'dps_class',       3,  'Hunter'),
('lfg',   0,    'dps_class',       9,  'Warlock'),
('lfg',   0,    'dps_class',       1,  'Warrior (Fury)'),
('guild', 2,    'bg_night',        10, 'battleground night: Warsong Gulch from 10'),
('guild', 3,    'bg_night',        20, 'battleground night: Arathi Basin from 20'),
('guild', 1157, 'bg_night',        30, 'battleground night: Darkspear Islands from 30'),
('guild', 1,    'bg_night',        51, 'battleground night: Alterac Valley from 51'),
('guild', 409,  'raid_night',      60, 'raid night: gather at the Molten Core door in Blackrock Mountain');
