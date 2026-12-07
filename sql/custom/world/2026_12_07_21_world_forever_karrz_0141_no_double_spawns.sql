-- Karrz ForeverCore 0.1.41 spawns that stand on top of a spawn we already have.
-- Karrz's quest and live-capture files of 0.1.41 place about 2,800 creatures and objects in his own guid blocks
-- (creature 48163000-48177999 and 987600000-987603999; gameobject 48160000-48178999, 987602000-987604999 and three single
-- guids). Our world already spawns some of the same spots (our gap batches and the world data place Wowhead pins too), so
-- the same creature or object would stand twice. Checked against the PTR on 2026-12-07: 97 of them are within 5 yards of a
-- spawn of the same entry on the same map (31 of those Karrz's own 2026_11_30_92 already removes; Riverglades soil piles,
-- Hyjal treasures, Azshara and Blasted Lands quest targets, live Riverglades creatures make up most of the rest).
-- This removes each 0.1.41 spawn that has a spawn of the same entry from
-- outside those blocks within 5 yards (x, y and z each), with the rows that hang on it. Our spawns stay. Safe to run again.

DROP TEMPORARY TABLE IF EXISTS `karrz0141_double_creature`;
CREATE TEMPORARY TABLE `karrz0141_double_creature` (`guid` BIGINT UNSIGNED NOT NULL PRIMARY KEY);
INSERT IGNORE INTO `karrz0141_double_creature` (`guid`)
SELECT k.`guid` FROM `creature` k
JOIN `creature` o ON o.`id` = k.`id` AND o.`map` = k.`map` AND o.`guid` <> k.`guid`
 AND ABS(o.`position_x` - k.`position_x`) < 5 AND ABS(o.`position_y` - k.`position_y`) < 5 AND ABS(o.`position_z` - k.`position_z`) < 5
WHERE (k.`guid` BETWEEN 48163000 AND 48177999 OR k.`guid` BETWEEN 987600000 AND 987603999)
  AND NOT (o.`guid` BETWEEN 48163000 AND 48177999 OR o.`guid` BETWEEN 987600000 AND 987603999);

DELETE a FROM `creature_addon` a JOIN `karrz0141_double_creature` d ON d.`guid` = a.`guid`;
DELETE p FROM `pool_members` p JOIN `karrz0141_double_creature` d ON p.`type` = 0 AND d.`guid` = p.`spawnId`;
DELETE e FROM `game_event_creature` e JOIN `karrz0141_double_creature` d ON d.`guid` = e.`guid`;
DELETE c FROM `creature` c JOIN `karrz0141_double_creature` d ON d.`guid` = c.`guid`;
DROP TEMPORARY TABLE `karrz0141_double_creature`;

DROP TEMPORARY TABLE IF EXISTS `karrz0141_double_gameobject`;
CREATE TEMPORARY TABLE `karrz0141_double_gameobject` (`guid` BIGINT UNSIGNED NOT NULL PRIMARY KEY);
INSERT IGNORE INTO `karrz0141_double_gameobject` (`guid`)
SELECT k.`guid` FROM `gameobject` k
JOIN `gameobject` o ON o.`id` = k.`id` AND o.`map` = k.`map` AND o.`guid` <> k.`guid`
 AND ABS(o.`position_x` - k.`position_x`) < 5 AND ABS(o.`position_y` - k.`position_y`) < 5 AND ABS(o.`position_z` - k.`position_z`) < 5
WHERE (k.`guid` BETWEEN 48160000 AND 48178999 OR k.`guid` BETWEEN 987602000 AND 987604999 OR k.`guid` IN (838009200, 838009300, 980710100))
  AND NOT (o.`guid` BETWEEN 48160000 AND 48178999 OR o.`guid` BETWEEN 987602000 AND 987604999 OR o.`guid` IN (838009200, 838009300, 980710100));

DELETE a FROM `gameobject_addon` a JOIN `karrz0141_double_gameobject` d ON d.`guid` = a.`guid`;
DELETE p FROM `pool_members` p JOIN `karrz0141_double_gameobject` d ON p.`type` = 1 AND d.`guid` = p.`spawnId`;
DELETE e FROM `game_event_gameobject` e JOIN `karrz0141_double_gameobject` d ON d.`guid` = e.`guid`;
DELETE g FROM `gameobject` g JOIN `karrz0141_double_gameobject` d ON d.`guid` = g.`guid`;
DROP TEMPORARY TABLE `karrz0141_double_gameobject`;
