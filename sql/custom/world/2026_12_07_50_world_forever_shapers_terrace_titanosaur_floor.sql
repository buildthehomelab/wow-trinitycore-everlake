-- The Shaper's Terrace (map 3001): Titanosaur (253201, spawn 48141045) stands under the floor and falls without end.
-- From Karrz1/ForeverCore PR #514 (GPL-3.0), part 1: the spawn from the 0.1.40 live capture (2026_11_29_60) is at z 18.327,
-- under the terrain. Moved to the spot seen in game with .gps: X -5681.807617, Y -760.521851, Z 24.485821, orientation 4.669829
-- (a standing spawn, as before). The guard only moves the row that still has the old spot (float columns, so with a tolerance),
-- so it changes nothing after a .npc move. Safe to run again.
-- Not taken from #514: the template scales (ours are per display, live's values, in 2026_12_05_41), the Vitrix and Bolt spawns
-- (ours are summoned by their Archival Panels, no static spawn), and the Izha'Rel / Tor'Rel move (their spawns stand on the
-- ground with their ravasaur pack; Karrz calls his spots provisional).
UPDATE `creature` SET `position_x` = -5681.807617, `position_y` = -760.521851, `position_z` = 24.485821, `orientation` = 4.669829
WHERE `guid` = 48141045 AND `id` = 253201 AND `map` = 3001
  AND ABS(`position_x` - (-5681.71)) < 0.01 AND ABS(`position_y` - (-647.823)) < 0.01 AND ABS(`position_z` - 18.327) < 0.01;
