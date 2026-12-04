-- Stormwind: Lil Timmy's White Kitten (spawn 20053705, entry 7386) walks with him (spawn 20045501, entry 8666) instead of
-- standing at its spawn point. Timmy already walks his VMaNGOS 1.12 canal path (800455010, 2026_11_17_20), so the kitten
-- joins him as a formation member at his side. A formation, not SmartAI: entry 7386 is also the White Kitten companion pet
-- players summon, and an entry-wide AI would change that pet too. Karrz1/ForeverCore #482 reported both standing still.
-- Safe to run again.

DELETE FROM `creature_formations` WHERE `memberGUID` IN (20045501, 20053705);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(20045501,20045501,0,0,0,0,0),
(20045501,20053705,2,90,0,0,0);

UPDATE `creature` SET `MovementType` = 0, `wander_distance` = 0 WHERE `guid` = 20053705 AND `id` = 7386;
