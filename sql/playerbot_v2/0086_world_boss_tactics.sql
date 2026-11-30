-- Migration: 0086_world_boss_tactics
-- Date:    2026-11-29
-- Purpose: What the world bots do while a world boss is up, kept in the shared DB so it can be changed without a rebuild
--          (`.playerbot reload`). Bot/World/WorldBossTactics.h loads the table. The fight itself is the raid rules'
--          (Bot/Raid/RaidEncounterData_WORLD.cpp).
--
--          playerbot_v2_world_boss_tactic
--            entry     the boss's creature entry (found by its spawn)
--            kind      avoid     while it lives, bots under level `level_min` keep out of `radius` yards around it (they leave
--                                and drop quest objectives in there). The bots waiting by it (gather) are not sent away
--                      announce  when it is seen up, a free world bot of level 50 or more near it says `note` in General, once a spawn
--                      gather    `share` percent of the free world bots of [level_min, level_max] within `value` yards of it (1500
--                                when 0) go and wait `radius` yards from it for `linger_min` minutes, and join the fight once a
--                                real player fights it. Bots never pull it: the kill and the loot stay the players'
--            enabled   0 = leave the row out without deleting it
--            comment   for people reading the table
--
--          Rows here: the six world bosses of the PTR world (2026-11-29): Azuregos in Azshara, Lord Kazzak in the Blasted Lands and
--          the Dragons of Nightmare at their portals (Ysondre in the Hinterlands, Lethon in Feralas, Emeriss in Duskwood, Taerar in
--          Ashenvale). The avoid rows keep every bot out (level 61): a bot that walks into a boss pulls it, and each player Kazzak
--          kills heals him. Only the bots waiting by it (gather) are let near.
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_world_boss_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_world_boss_tactic (
    id          INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    entry       INT UNSIGNED      NOT NULL,
    kind        VARCHAR(16)       NOT NULL,
    radius      FLOAT             NOT NULL DEFAULT 60,
    share       TINYINT UNSIGNED  NOT NULL DEFAULT 10,
    level_min   TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    level_max   TINYINT UNSIGNED  NOT NULL DEFAULT 60,
    linger_min  SMALLINT UNSIGNED NOT NULL DEFAULT 30,
    value       INT UNSIGNED      NOT NULL DEFAULT 0,
    note        VARCHAR(255)      NOT NULL DEFAULT '',
    enabled     TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    comment     VARCHAR(255)      NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_entry_kind_note (entry, kind, note)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_world_boss_tactic
    (entry, kind, radius, share, level_min, level_max, linger_min, value, note, comment) VALUES
(6109, 'avoid', 80, 0, 61, 60, 0, 0, '', 'Azuregos: keep the levelling bots of Azshara away'),
(6109, 'announce', 0, 0, 1, 60, 0, 0, 'Azuregos is up in Azshara, anyone putting a raid together?', 'Azuregos'),
(6109, 'gather', 70, 15, 58, 60, 30, 1500, '', 'Azuregos: level 58+ bots wait for a raid'),
(12397, 'avoid', 100, 0, 61, 60, 0, 0, '', 'Lord Kazzak: he attacks anyone near, and heals on every kill'),
(12397, 'announce', 0, 0, 1, 60, 0, 0, 'Lord Kazzak is up in the Blasted Lands, careful on the road to the Dark Portal', 'Lord Kazzak'),
(12397, 'gather', 90, 0, 58, 60, 30, 1500, '', 'Lord Kazzak: share 0 (off): every player he kills heals him, so bots joining a raid and dying would only make him harder'),
(14887, 'avoid', 80, 0, 61, 60, 0, 0, '', 'Ysondre at Seradane'),
(14887, 'announce', 0, 0, 1, 60, 0, 0, 'Ysondre is up at Seradane in the Hinterlands', 'Ysondre'),
(14887, 'gather', 70, 15, 58, 60, 30, 1500, '', 'Ysondre: level 58+ bots wait for a raid'),
(14888, 'avoid', 80, 0, 61, 60, 0, 0, '', 'Lethon at the Dream Bough'),
(14888, 'announce', 0, 0, 1, 60, 0, 0, 'Lethon is up at the Dream Bough in Feralas', 'Lethon'),
(14888, 'gather', 70, 15, 58, 60, 30, 1500, '', 'Lethon: level 58+ bots wait for a raid'),
(14889, 'avoid', 80, 0, 61, 60, 0, 0, '', 'Emeriss at the Twilight Grove'),
(14889, 'announce', 0, 0, 1, 60, 0, 0, 'Emeriss is up at the Twilight Grove in Duskwood', 'Emeriss'),
(14889, 'gather', 70, 15, 58, 60, 30, 1500, '', 'Emeriss: level 58+ bots wait for a raid'),
(14890, 'avoid', 80, 0, 61, 60, 0, 0, '', 'Taerar at Bough Shadow'),
(14890, 'announce', 0, 0, 1, 60, 0, 0, 'Taerar is up at Bough Shadow in Ashenvale', 'Taerar'),
(14890, 'gather', 70, 15, 58, 60, 30, 1500, '', 'Taerar: level 58+ bots wait for a raid');
