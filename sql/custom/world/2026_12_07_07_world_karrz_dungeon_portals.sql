-- Dungeon entrance portals and triggers, from Karrz1/ForeverCore#522 (2026_12_05_05..17), the parts that fit our data.
-- Safe to run again.

-- 1. The server's blue portal objects (template 1100001, display 672) at the classic dungeon entrances and exits render
--    doubled next to the client's own portal, rotated and misplaced. WoW Forever has no server object there. The teleports
--    do not depend on these objects (type 5, no script). Sunken Temple (21500008) and Dire Maul 2 and 6 (21500023, 21500027)
--    stay. The rows are in 2026_10_13_40_world_classic_instance_portal_spawns.sql if they are ever wanted back.
DELETE FROM `gameobject` WHERE `id` = 1100001 AND `guid` IN (21500001, 21500002, 21500003, 21500004, 21500005, 21500006,
  21500007, 21500009, 21500010, 21500011, 21500012, 21500013, 21500014, 21500015, 21500016, 21500017, 21500018, 21500019,
  21500020, 21500021, 21500024);

-- 2. Dire Maul 2 (21500023) and Dire Maul 6 (21500027): turned 90 degrees, orientation pi/2.
UPDATE `gameobject` SET `orientation` = 1.570796, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.707107, `rotation3` = 0.707107
WHERE `guid` IN (21500023, 21500027) AND `id` = 1100001;

-- 3. Krol'dok Stronghold: blue portals on the entrance (areatrigger spawn 32, map 0) and exit (spawn 33, map 3039) triggers,
--    which had no visual. Same INFERRED spot as the triggers. The exit portal loads with the instance difficulty, as spawn 33.
DELETE FROM `gameobject` WHERE `guid` IN (21500035, 21500036);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`,
  `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(21500035, 1100001, 0, '0', -7669.7, -3710.4, 157.5, 0, 0, 0, 0, 1, 0, 255, 1),
(21500036, 1100001, 3039, '1,201', -7669.7, -3710.4, 157.5, 0, 0, 0, 0, 1, 0, 255, 1);

-- 4. Stratholme front exits. Teleports 6210 (Front Right Exit, safe location 3962) and 6211 (Front Left Exit, 3963) have no
--    trigger, so the front exits did nothing. Flat discs on map 329 at the points found in game: a cylinder of radius 4 and
--    height 2 from Z - 1 to Z + 1 (ShapeData2 = height, ShapeData4 = Z offset).
DELETE FROM `areatrigger_template` WHERE `IsCustom` = 1 AND `Id` IN (330, 331, 332);
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(330, 1, 0, 0, 0, 0),
(331, 1, 0, 0, 0, 0),
(332, 1, 0, 0, 0, 0);
DELETE FROM `areatrigger_template_actions` WHERE `IsCustom` = 1 AND `AreaTriggerId` IN (330, 331, 332);
INSERT INTO `areatrigger_template_actions` (`AreaTriggerId`, `IsCustom`, `ActionType`, `ActionParam`, `TargetType`) VALUES
(330, 1, 2, 3962, 5),
(331, 1, 2, 3963, 5),
(332, 1, 2, 1104131, 5);
DELETE FROM `areatrigger_create_properties` WHERE `IsCustom` = 1 AND `Id` IN (330, 331, 332);
INSERT INTO `areatrigger_create_properties` (`Id`,`IsCustom`,`AreaTriggerId`,`IsAreatriggerCustom`,`Flags`,`MoveCurveId`,`ScaleCurveId`,`MorphCurveId`,`FacingCurveId`,`AnimId`,`AnimKitId`,`DecalPropertiesId`,`SpellForVisuals`,`PositionalSoundKitId`,`TimeToTargetScale`,`Speed`,`SpeedIsTime`,`Shape`,`ShapeData0`,`ShapeData1`,`ShapeData2`,`ShapeData3`,`ShapeData4`,`ShapeData5`,`ShapeData6`,`ShapeData7`,`Roll`,`Pitch`,`Yaw`,`TargetRoll`,`TargetPitch`,`TargetYaw`,`ScriptName`,`VerifiedBuild`) VALUES
(330,1,330,1,0,0,0,0,0,-1,0,0,NULL,0,0,0,0,4,4,4,2,2,-1,-1,0,0,0,0,0,NULL,NULL,NULL,'',0),
(331,1,331,1,0,0,0,0,0,-1,0,0,NULL,0,0,0,0,4,4,4,2,2,-1,-1,0,0,0,0,0,NULL,NULL,NULL,'',0),
(332,1,332,1,0,0,0,0,0,-1,0,0,NULL,0,0,0,0,4,4,4,2,2,-1,-1,0,0,0,0,0,NULL,NULL,NULL,'',0);
DELETE FROM `areatrigger` WHERE `IsCustom` = 1 AND `SpawnId` IN (40, 41, 42);
INSERT INTO `areatrigger` (`SpawnId`,`AreaTriggerCreatePropertiesId`,`IsCustom`,`MapId`,`SpawnDifficulties`,`PosX`,`PosY`,`PosZ`,`Orientation`,`PhaseUseFlags`,`PhaseId`,`PhaseGroup`,`ScriptName`,`Comment`,`VerifiedBuild`) VALUES
(40,330,1,329,'1,201',3392.518066,-3396.645264,143.083344,0,1,0,0,'','Stratholme - front right exit (6210), flat disc at the point found in game',0),
(41,331,1,329,'1,201',3392.913086,-3362.071533,142.802948,0,1,0,0,'','Stratholme - front left exit (6211), flat disc at the point found in game',0),
(42,332,1,2959,'1,201',376.937408,524.673157,42.086868,0,1,0,0,'','City of Dalaran - sewer exit to the Sewer Grate (1104131), flat disc at the point found in game',0);

-- 5. Stratholme main gate entrances 2216 and 2217 landed inside the new front exit discs and sent the player straight back
--    out. The landings move along Y, out of the discs.
UPDATE `world_safe_locs` SET `LocY` = -3391.77 WHERE `ID` = 1102216 AND `MapID` = 329;
UPDATE `world_safe_locs` SET `LocY` = -3366.78 WHERE `ID` = 1102217 AND `MapID` = 329;

-- 6. City of Dalaran. The sewers had no way out (trigger 42 above). The sewer landing 1104130 was an INFERRED spot; it moves
--    to the point found in game (orientation 4.200402 rad, Facing is in degrees). The exit landing 1104131 was on the grate
--    itself and moves next to it. classic_instance_city_of_dalaran.cpp CodSewerLanding uses the same landing.
--    The Sewer Grate keeps its script and key check (Karrz's PR made it a plain door with an open trigger; not taken).
UPDATE `world_safe_locs` SET `LocX` = 373.670502, `LocY` = 519.839172, `LocZ` = 42.114391, `Facing` = 240.6653 WHERE `ID` = 1104130 AND `MapID` = 2959;
UPDATE `world_safe_locs` SET `LocX` = 382.756958, `LocY` = 530.924194, `LocZ` = 42.094795, `Facing` = 48.5009 WHERE `ID` = 1104131 AND `MapID` = 0;
