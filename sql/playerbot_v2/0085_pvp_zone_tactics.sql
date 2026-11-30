-- Migration: 0085_pvp_zone_tactics
-- Date:    2026-11-29
-- Purpose: What the world bots do in the zones where players fight each other, kept in the shared DB so it can be changed without
--          a rebuild (`.playerbot reload`). Bot/World/PvpZoneTactics.h loads the table. It adds to the world PvP of the bots
--          (Fleet/WorldPvp.h, Playerbot.World.Pvp.*: who keeps the flag on, who starts fights).
--
--          playerbot_v2_pvp_zone_tactic
--            zone      the AreaTable zone the row is for
--            kind      attack_pct  a hunter in the zone attacks an enemy it sees with `value` percent a roll (AttackPct elsewhere)
--                      hotspot     `share` percent of the hunters of `team` and [level_min, level_max] in the zone go to (map, x, y,
--                                  z) once every `value` minutes (120 when 0), stay within `radius` yards for `linger_min` minutes
--                                  (idle:pvp_hotspot_linger) and fight who they meet there. PvP and free-for-all realms only
--                      defend      a town of `team` at (map, x, y, z) within `radius`: a free world bot of that team in it attacks an
--                                  enemy player there who fights one of its own (idle:pvp_zone_defend)
--                      silithyst   Silithus: `share` percent of the free world bots of `team` and [level_min, level_max] in the zone
--                                  gather Silithyst for `linger_min` minutes every 6 hours and carry it to area trigger `value`, the
--                                  team's turn-in (idle:silithyst)
--                      note        `note` is told to the chat model of a bot in the zone
--            team      0 both, 1 Alliance, 2 Horde
--            (hotspot, defend and silithyst rows only act with world PvP on: Playerbot.World.Pvp.Enable on a PvP realm)
--            enabled   0 = leave the row out without deleting it
--            comment   for people reading the table
--
--          Rows here: the towns are where their guards and flight masters stand in the PTR world (2026-11-29): Tarren Mill and
--          Southshore in Hillsbrad, Grom'gol, the Rebel Camp and Nesingwary's Expedition in Stranglethorn, Hammerfall and Refuge
--          Pointe in Arathi, Revantusk Village and Aerie Peak in the Hinterlands, Kargath in the Badlands. The Silithyst turn-ins
--          are the outdoor PvP script's own area triggers (4162 Alliance, 4168 Horde).
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_pvp_zone_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_pvp_zone_tactic (
    id          INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    zone        INT UNSIGNED      NOT NULL,
    kind        VARCHAR(16)       NOT NULL,
    team        TINYINT UNSIGNED  NOT NULL DEFAULT 0,
    map         INT UNSIGNED      NOT NULL DEFAULT 0,
    x           FLOAT             NOT NULL DEFAULT 0,
    y           FLOAT             NOT NULL DEFAULT 0,
    z           FLOAT             NOT NULL DEFAULT 0,
    radius      FLOAT             NOT NULL DEFAULT 60,
    share       TINYINT UNSIGNED  NOT NULL DEFAULT 10,
    level_min   TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    level_max   TINYINT UNSIGNED  NOT NULL DEFAULT 60,
    linger_min  SMALLINT UNSIGNED NOT NULL DEFAULT 20,
    value       INT UNSIGNED      NOT NULL DEFAULT 0,
    note        VARCHAR(500)      NOT NULL DEFAULT '',
    enabled     TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    comment     VARCHAR(255)      NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_zone_kind_site (zone, kind, team, x, y)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_pvp_zone_tactic
    (zone, kind, team, map, x, y, z, radius, share, level_min, level_max, linger_min, value, note, comment) VALUES
(267, 'attack_pct', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 55, '', 'Hillsbrad Foothills: Tarren Mill against Southshore'),
(33, 'attack_pct', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 55, '', 'Stranglethorn Vale: the busiest world PvP zone'),
(45, 'attack_pct', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 50, '', 'Arathi Highlands'),
(47, 'attack_pct', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 50, '', 'The Hinterlands'),
(3, 'attack_pct', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 45, '', 'Badlands'),
(1377, 'attack_pct', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 60, '', 'Silithus: the Silithyst carriers'),
(267, 'hotspot', 1, 0, -20.0, -900.0, 58.0, 80, 15, 22, 45, 20, 120, '', 'Alliance raid on Tarren Mill'),
(267, 'hotspot', 2, 0, -820.0, -540.0, 15.0, 90, 15, 22, 45, 20, 120, '', 'Horde raid on Southshore'),
(33, 'hotspot', 0, 0, -11620.0, -52.0, 11.0, 50, 15, 32, 45, 20, 120, '', 'Nesingwary''s Expedition: both factions quest here'),
(33, 'hotspot', 1, 0, -12380.0, 165.0, 4.0, 60, 10, 35, 50, 20, 120, '', 'Alliance raid on Grom''gol Base Camp'),
(33, 'hotspot', 2, 0, -11320.0, -200.0, 75.0, 50, 10, 30, 45, 20, 120, '', 'Horde raid on the Rebel Camp'),
(45, 'hotspot', 1, 0, -930.0, -3510.0, 68.0, 80, 10, 32, 50, 20, 120, '', 'Alliance raid on Hammerfall'),
(45, 'hotspot', 2, 0, -1250.0, -2525.0, 25.0, 80, 10, 32, 50, 20, 120, '', 'Horde raid on Refuge Pointe'),
(47, 'hotspot', 1, 0, -610.0, -4630.0, 8.0, 80, 10, 42, 55, 20, 120, '', 'Alliance raid on Revantusk Village'),
(47, 'hotspot', 2, 0, 282.0, -2001.0, 195.0, 90, 10, 42, 55, 20, 120, '', 'Horde raid on Aerie Peak'),
(3, 'hotspot', 1, 0, -6650.0, -2200.0, 248.0, 70, 10, 36, 50, 20, 120, '', 'Alliance raid on Kargath'),
(267, 'defend', 2, 0, -20.0, -900.0, 58.0, 80, 0, 1, 60, 0, 0, '', 'Tarren Mill'),
(267, 'defend', 1, 0, -820.0, -540.0, 15.0, 90, 0, 1, 60, 0, 0, '', 'Southshore'),
(33, 'defend', 0, 0, -11620.0, -52.0, 11.0, 50, 0, 1, 60, 0, 0, '', 'Nesingwary''s Expedition'),
(33, 'defend', 2, 0, -12380.0, 165.0, 4.0, 60, 0, 1, 60, 0, 0, '', 'Grom''gol Base Camp'),
(33, 'defend', 1, 0, -11320.0, -200.0, 75.0, 50, 0, 1, 60, 0, 0, '', 'Rebel Camp'),
(45, 'defend', 2, 0, -930.0, -3510.0, 68.0, 80, 0, 1, 60, 0, 0, '', 'Hammerfall'),
(45, 'defend', 1, 0, -1250.0, -2525.0, 25.0, 80, 0, 1, 60, 0, 0, '', 'Refuge Pointe'),
(47, 'defend', 2, 0, -610.0, -4630.0, 8.0, 80, 0, 1, 60, 0, 0, '', 'Revantusk Village'),
(47, 'defend', 1, 0, 282.0, -2001.0, 195.0, 90, 0, 1, 60, 0, 0, '', 'Aerie Peak'),
(3, 'defend', 2, 0, -6650.0, -2200.0, 248.0, 70, 0, 1, 60, 0, 0, '', 'Kargath'),
(1377, 'silithyst', 1, 1, 0, 0, 0, 0, 25, 55, 60, 40, 4162, '', 'Alliance Silithyst gatherers, turn-in trigger 4162'),
(1377, 'silithyst', 2, 1, 0, 0, 0, 0, 25, 55, 60, 40, 4168, '', 'Horde Silithyst gatherers, turn-in trigger 4168'),
(267, 'note', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 0, 'Tarren Mill (Horde, up in the hills) and Southshore (Alliance, on the coast) raid each other all day, and the guards of both towns join in.', 'Hillsbrad'),
(33, 'note', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 0, 'Stranglethorn is where most world PvP happens: players wait at Nesingwary''s camp, at the Grom''gol and Rebel Camp quest hubs and on the road to Booty Bay.', 'Stranglethorn'),
(1377, 'note', 0, 0, 0, 0, 0, 0, 0, 1, 60, 0, 0, 'Silithyst comes from the geysers in the desert. Carry it to your faction''s camp by Cenarion Hold: 200 turn-ins give the whole faction Cenarion Favor. A carrier who dies drops a mound anyone can pick up.', 'Silithus');
