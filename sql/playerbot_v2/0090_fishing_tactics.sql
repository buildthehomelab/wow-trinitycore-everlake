-- Migration: 0090_fishing_tactics
-- Date:    2026-12-02
-- Purpose: The world bots go fishing, kept in the shared DB so it can be changed without a rebuild (`.playerbot reload`).
--          Bot/World/FishingTactics.h loads the table.
--
--          playerbot_v2_fishing_tactic
--            kind      zone   `share` percent of the free world bots of [level_min, level_max] in zone `zone` with enough Fishing skill
--                             (the water's level in skill_fishing_base_level + `value`, so they land `value` + 5 of 100 casts or more)
--                             go fishing for up to `linger_min` minutes of every 6 hours, within `radius` yards of where they are:
--                             the nearest fishing pool that is up, else plain water by a pool's spawn point or a shore. At most 2
--                             bots at a pool, 3 at a shore. A pool a real player stands by is the player's
--                      shore  places by plain water: the spawns of the creatures whose title is `note` (the fishing trainers), else those
--                             of creature `value`, else (map, x, y, z). The bot looks for the water's edge within `radius` yards (100
--                             at most). Every zone row uses the shores in reach
--            enabled   0 = leave the row out without deleting it
--            comment   for people reading the table
--          The pools need no rows: every open-world spawn of a fishing hole (gameobject type 25) is found at load.
--
--          Rows here: one a zone of the two continents, its levels about the zone's own. Checked on the PTR world (2026-12-02):
--          1436 pool spawns on the two continents. Winterspring and the Eastern Plaguelands have no row: their water (330) is over the
--          300 a bot's Fishing reaches.
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_fishing_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_fishing_tactic (
    id          INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    zone        INT UNSIGNED      NOT NULL DEFAULT 0,
    kind        VARCHAR(16)       NOT NULL,
    map         INT UNSIGNED      NOT NULL DEFAULT 0,
    x           FLOAT             NOT NULL DEFAULT 0,
    y           FLOAT             NOT NULL DEFAULT 0,
    z           FLOAT             NOT NULL DEFAULT 0,
    radius      FLOAT             NOT NULL DEFAULT 350,
    share       TINYINT UNSIGNED  NOT NULL DEFAULT 0,
    level_min   TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    level_max   TINYINT UNSIGNED  NOT NULL DEFAULT 60,
    linger_min  SMALLINT UNSIGNED NOT NULL DEFAULT 20,
    value       INT UNSIGNED      NOT NULL DEFAULT 0,
    note        VARCHAR(100)      NOT NULL DEFAULT '',
    enabled     TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    comment     VARCHAR(255)      NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_kind_zone_site (kind, zone, value, note, map, x, y)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_fishing_tactic
    (zone, kind, radius, share, level_min, level_max, linger_min, value, note, comment) VALUES
(12, 'zone', 350, 8, 5, 15, 15, 20, '', 'Elwynn Forest'),
(14, 'zone', 350, 8, 5, 15, 15, 20, '', 'Durotar'),
(1, 'zone', 350, 8, 5, 15, 15, 20, '', 'Dun Morogh'),
(85, 'zone', 350, 8, 5, 15, 15, 20, '', 'Tirisfal Glades'),
(141, 'zone', 350, 8, 5, 15, 15, 20, '', 'Teldrassil'),
(215, 'zone', 350, 8, 5, 15, 15, 20, '', 'Mulgore'),
(40, 'zone', 350, 8, 10, 22, 20, 20, '', 'Westfall'),
(38, 'zone', 350, 8, 10, 22, 20, 20, '', 'Loch Modan'),
(148, 'zone', 350, 8, 10, 22, 20, 20, '', 'Darkshore'),
(17, 'zone', 350, 8, 10, 27, 20, 20, '', 'The Barrens'),
(130, 'zone', 350, 8, 10, 22, 20, 20, '', 'Silverpine Forest'),
(44, 'zone', 350, 10, 15, 27, 20, 20, '', 'Redridge Mountains'),
(331, 'zone', 350, 10, 18, 32, 20, 20, '', 'Ashenvale'),
(406, 'zone', 350, 10, 15, 29, 20, 20, '', 'Stonetalon Mountains'),
(11, 'zone', 350, 10, 20, 32, 20, 20, '', 'Wetlands'),
(267, 'zone', 350, 10, 20, 32, 20, 20, '', 'Hillsbrad Foothills'),
(10, 'zone', 350, 10, 18, 32, 20, 20, '', 'Duskwood'),
(36, 'zone', 350, 10, 30, 42, 20, 20, '', 'Alterac Mountains'),
(45, 'zone', 350, 10, 30, 42, 20, 20, '', 'Arathi Highlands'),
(400, 'zone', 350, 10, 25, 37, 20, 20, '', 'Thousand Needles'),
(405, 'zone', 350, 10, 30, 42, 20, 20, '', 'Desolace'),
(15, 'zone', 350, 10, 35, 47, 20, 20, '', 'Dustwallow Marsh'),
(33, 'zone', 350, 10, 30, 47, 20, 20, '', 'Stranglethorn Vale'),
(8, 'zone', 350, 10, 35, 47, 20, 20, '', 'Swamp of Sorrows'),
(440, 'zone', 350, 10, 40, 52, 20, 20, '', 'Tanaris'),
(357, 'zone', 350, 10, 40, 52, 20, 20, '', 'Feralas'),
(47, 'zone', 350, 10, 40, 52, 20, 20, '', 'The Hinterlands'),
(16, 'zone', 350, 10, 45, 57, 20, 20, '', 'Azshara'),
(361, 'zone', 350, 10, 48, 57, 20, 20, '', 'Felwood'),
(490, 'zone', 350, 10, 48, 57, 20, 20, '', 'Un''Goro Crater'),
(28, 'zone', 350, 10, 50, 60, 20, 20, '', 'Western Plaguelands'),
(493, 'zone', 350, 10, 50, 60, 20, 20, '', 'Moonglade'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fishing Trainer', 'By every fishing trainer'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fishing Trainer & Supplies', 'By every fishing trainer'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fisherman', 'By every fisherman'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Superior Fisherman', 'By every fisherman'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fisherman Supplies', 'By every seller of fishing gear'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fish Merchant & Supplies', 'By every seller of fishing gear'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fishing Supplier', 'By every seller of fishing gear'),
(0, 'shore', 60, 0, 1, 60, 20, 0, 'Fishing Supplies', 'By every seller of fishing gear');
