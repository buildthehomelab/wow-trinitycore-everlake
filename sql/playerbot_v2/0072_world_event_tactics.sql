-- Migration: 0072_world_event_tactics
-- Date:    2026-11-29
-- Purpose: What the bots do during the world events, kept in the shared DB so it can be changed without a rebuild
--          (`.playerbot reload`). Bot/World/WorldEventTactics.h loads the table.
--
--          playerbot_v2_world_event_tactic
--            event_id  the game_event entry
--            kind      visit         while the event runs, `share` percent of the free world bots of [level_min, level_max] and
--                                    of `team` (0 both, 1 Alliance, 2 Horde) on that continent travel to (map, x, y, z), stay
--                                    within `radius` yards for `linger_min` minutes (idle:world_event_linger: the event's quests
--                                    and vendors are taken there by the usual rules), then go back to their levelling. A bot goes
--                                    once an occurrence, to the nearest site of its continent, never with an owner, a group or
--                                    another trip under way
--                      call_to_arms  while the event runs, bots joining battlegrounds on their own prefer battleground `value`
--                                    (BattlemasterList id)
--            team map x y z radius share level_min level_max linger_min   visit rows (0 otherwise)
--            value     call_to_arms rows: the battleground
--            enabled   0 = leave the row out without deleting it
--            comment   for people reading the table
--
--          Rows here: the sites are where each event's NPCs stand in the PTR world (game_event_creature spawns, 2026-11-29): the
--          Darkmoon Faire in Elwynn and Mulgore, the Lunar Festival in Moonglade and the six capitals, the Midsummer bonfires of
--          the capitals, Greatfather Winter, the Harvest Festival heroes, the Hallow's End Wickerman and Southshore, and the
--          Stranglethorn Fishing Extravaganza in Booty Bay. Love is in the Air and Children's Week have no site of three or more
--          NPCs in the world data, so none here. The three Call to Arms weekends point at their battlegrounds.
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_world_event_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_world_event_tactic (
    id          INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    event_id    SMALLINT UNSIGNED NOT NULL,
    kind        VARCHAR(16)       NOT NULL,
    team        TINYINT UNSIGNED  NOT NULL DEFAULT 0,
    map         INT UNSIGNED      NOT NULL DEFAULT 0,
    x           FLOAT             NOT NULL DEFAULT 0,
    y           FLOAT             NOT NULL DEFAULT 0,
    z           FLOAT             NOT NULL DEFAULT 0,
    radius      FLOAT             NOT NULL DEFAULT 40,
    share       TINYINT UNSIGNED  NOT NULL DEFAULT 10,
    level_min   TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    level_max   TINYINT UNSIGNED  NOT NULL DEFAULT 60,
    linger_min  SMALLINT UNSIGNED NOT NULL DEFAULT 15,
    value       INT UNSIGNED      NOT NULL DEFAULT 0,
    enabled     TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    comment     VARCHAR(255)      NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_event_kind_site (event_id, kind, map, x, y, value)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_world_event_tactic
    (event_id, kind, team, map, x, y, z, radius, share, level_min, level_max, linger_min, value, comment) VALUES
(4, 'visit', 0, 0, -9561.0, 103.6, 59.0, 60, 15, 10, 60, 20, 0, 'Darkmoon Faire in Elwynn Forest (Goldshire road): the games, Sayge, the ticket turn-ins'),
(5, 'visit', 0, 1, -1611.2, 114.5, -17.5, 60, 15, 10, 60, 20, 0, 'Darkmoon Faire in Mulgore (by Thunder Bluff)'),
(7, 'visit', 0, 1, 7586.6, -2221.2, 471.5, 60, 5, 10, 60, 20, 0, 'Lunar Festival: Nighthaven in Moonglade, the main celebration'),
(7, 'visit', 1, 0, -4662.8, -956.1, 500.5, 40, 10, 10, 60, 15, 0, 'Lunar Festival: Ironforge (Elder Bronzebeard)'),
(7, 'visit', 1, 0, -8748.5, 1074.2, 90.6, 40, 10, 10, 60, 15, 0, 'Lunar Festival: Stormwind'),
(7, 'visit', 1, 1, 10151.2, 2598.9, 1330.9, 40, 10, 10, 60, 15, 0, 'Lunar Festival: Darnassus'),
(7, 'visit', 2, 0, 1638.0, 239.9, 62.7, 40, 10, 10, 60, 15, 0, 'Lunar Festival: Undercity'),
(7, 'visit', 2, 1, 1977.0, -4253.5, 31.8, 40, 10, 10, 60, 15, 0, 'Lunar Festival: Orgrimmar'),
(7, 'visit', 2, 1, -1031.9, -230.5, 160.2, 40, 10, 10, 60, 15, 0, 'Lunar Festival: Thunder Bluff'),
(1, 'visit', 1, 0, -4700.3, -1224.3, 502.3, 40, 10, 10, 60, 15, 0, 'Midsummer Fire Festival: Ironforge bonfire'),
(1, 'visit', 1, 0, -8832.5, 859.0, 99.4, 40, 10, 10, 60, 15, 0, 'Midsummer Fire Festival: Stormwind bonfire'),
(1, 'visit', 1, 1, 8709.7, 935.4, 14.8, 40, 10, 10, 60, 15, 0, 'Midsummer Fire Festival: Darnassus bonfire'),
(1, 'visit', 2, 0, 1642.1, 239.8, 63.0, 40, 10, 10, 60, 15, 0, 'Midsummer Fire Festival: Undercity bonfire'),
(1, 'visit', 2, 1, 1958.6, -4277.9, 30.3, 40, 10, 10, 60, 15, 0, 'Midsummer Fire Festival: Orgrimmar bonfire'),
(1, 'visit', 2, 1, -1035.9, 297.2, 136.7, 40, 10, 10, 60, 15, 0, 'Midsummer Fire Festival: Thunder Bluff bonfire'),
(2, 'visit', 1, 0, -4914.4, -976.1, 501.5, 40, 10, 10, 60, 15, 0, 'Feast of Winter Veil: Greatfather Winter in Ironforge'),
(2, 'visit', 2, 1, 1630.7, -4438.4, 15.6, 40, 10, 10, 60, 15, 0, 'Feast of Winter Veil: Great-father Winter in Orgrimmar'),
(11, 'visit', 1, 0, -5079.6, -792.5, 495.7, 30, 10, 10, 60, 15, 0, 'Harvest Festival: Wagner Hammerstrike by Ironforge''s gates'),
(11, 'visit', 2, 1, 1321.0, -4421.8, 26.7, 30, 10, 10, 60, 15, 0, 'Harvest Festival: Javnir Nashak outside Orgrimmar'),
(12, 'visit', 2, 0, 1731.8, 522.0, 36.0, 40, 10, 10, 60, 15, 0, 'Hallow''s End: the Wickerman by Undercity'),
(12, 'visit', 1, 0, -835.5, -528.5, 12.0, 40, 10, 10, 60, 15, 0, 'Hallow''s End: Southshore (Sergeant Hartman''s stink bombs)'),
(40, 'visit', 0, 0, -14438.0, 474.4, 16.0, 40, 10, 35, 60, 20, 0, 'Stranglethorn Fishing Extravaganza: Riggle Bassbait in Booty Bay'),
(19, 'call_to_arms', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 'Call to Arms: Warsong Gulch weekend'),
(20, 'call_to_arms', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 'Call to Arms: Arathi Basin weekend'),
(18, 'call_to_arms', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 'Call to Arms: Alterac Valley weekend');
