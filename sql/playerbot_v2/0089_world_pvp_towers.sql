-- Migration: 0089_world_pvp_towers
-- Date:    2026-12-01
-- Purpose: The towers of world PvP, as rows of kind `tower` in playerbot_v2_pvp_zone_tactic (0085). Bot/World/PvpZoneTactics.h
--          loads them. The four towers of the Eastern Plaguelands (zone 139) each have a banner, a control zone gameobject
--          (type 29, 80 yards): the flagged players of a side standing by it move its bar, five more than the other side take it
--          in 8 minutes, one more in 20.
--
--          tower  `value` the banner's gameobject entry (its spawn is the tower's place: x, y, z here are only for reading and the
--                 table's unique key), `note` the tower's name. `share` percent of the hunters of `team` and [level_min,
--                 level_max] in the zone take up tower duty for `linger_min` minutes of every 6 hours: they go to the tower their
--                 side needs most (one of their own being taken first, then the nearest their side does not hold in full), stand
--                 within `radius` yards of the banner and fight whoever comes, until their side holds it in full and nobody contests
--                 it: then on to the next. At most 5 bots of a side go to one tower. When enemies outnumber a side at a tower it
--                 holds, one of that side's tower bots calls for help in General (at most every 5 minutes a tower).
--          Only with world PvP on (Playerbot.World.Pvp.Enable on a PvP or free-for-all realm), as the hotspots.
--
--          Banners, from the PTR world (2026-12-01): 181899 Northpass, 182096 Crown Guard, 182097 Eastwall, 182098 Plaguewood
--          (by where they stand). Levels 53-60: the zone's own.
-- Reverts: yes (DELETE FROM {SHARED}.playerbot_v2_pvp_zone_tactic WHERE kind = 'tower' OR (zone = 139 AND kind = 'note')).

-- @target: shared

INSERT IGNORE INTO {SHARED}.playerbot_v2_pvp_zone_tactic
    (zone, kind, team, map, x, y, z, radius, share, level_min, level_max, linger_min, value, note, comment) VALUES
(139, 'tower', 0, 0, 3181.08, -4379.36, 174.123, 25, 20, 53, 60, 45, 181899, 'Northpass Tower', 'Eastern Plaguelands: Northpass Tower banner'),
(139, 'tower', 0, 0, 1860.85, -3731.23, 196.716, 25, 20, 53, 60, 45, 182096, 'Crown Guard Tower', 'Eastern Plaguelands: Crown Guard Tower banner'),
(139, 'tower', 0, 0, 2574.51, -4794.89, 144.704, 25, 20, 53, 60, 45, 182097, 'Eastwall Tower', 'Eastern Plaguelands: Eastwall Tower banner'),
(139, 'tower', 0, 0, 2962.71, -3042.31, 154.789, 25, 20, 53, 60, 45, 182098, 'Plaguewood Tower', 'Eastern Plaguelands: Plaguewood Tower banner'),
(139, 'note', 0, 0, 0, 0, 0, 60, 0, 1, 60, 20, 0, 'Eastern Plaguelands has four towers players fight over: Northpass, Crown Guard, Eastwall and Plaguewood. Stand by a tower''s banner with your PvP flag on to move its bar. More of your side than theirs takes it.', 'Eastern Plaguelands: the towers');
