-- Eastern Plaguelands towers: world PvP script outdoorpvp_ep (src/server/scripts/OutdoorPvP/OutdoorPvPEP.cpp).
-- The banners (181899, 182096-182098), the small banners (182106) and the quest credit doodads are spawned already.

DELETE FROM `outdoorpvp_template` WHERE `TypeId` = 6;
INSERT INTO `outdoorpvp_template` (`TypeId`, `ScriptName`, `comment`) VALUES
(6, 'outdoorpvp_ep', 'Eastern Plaguelands');

-- tower icons (client AreaPOI 1749-1777) and tower counts, for the players of the zone
DELETE FROM `world_state` WHERE `ID` IN (2327,2328,2352,2353,2354,2355,2356,2357,2358,2359,2360,2361,2362,2363,2364,2365,2366,2367,2368,2369,2370,2371,2372,2373,2374,2375,2376,2377,2378,2379);
INSERT INTO `world_state` (`ID`, `DefaultValue`, `MapIDs`, `AreaIDs`, `ScriptName`, `Comment`) VALUES
(2327, 0, '0', '139', '', 'Eastern Plaguelands: towers held by the Alliance'),
(2328, 0, '0', '139', '', 'Eastern Plaguelands: towers held by the Horde'),
(2352, 1, '0', '139', '', 'Eastern Plaguelands: Northpass Tower neutral'),
(2353, 1, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower neutral'),
(2354, 0, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower Alliance'),
(2355, 1, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower neutral'),
(2356, 0, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower Horde'),
(2357, 0, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower progressing, Alliance'),
(2358, 0, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower progressing, Horde'),
(2359, 0, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower contested, Alliance'),
(2360, 0, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower contested, Horde'),
(2361, 1, '0', '139', '', 'Eastern Plaguelands: Eastwall Tower neutral'),
(2362, 0, '0', '139', '', 'Eastern Plaguelands: Northpass Tower contested, Alliance'),
(2363, 0, '0', '139', '', 'Eastern Plaguelands: Northpass Tower contested, Horde'),
(2364, 0, '0', '139', '', 'Eastern Plaguelands: Northpass Tower progressing, Alliance'),
(2365, 0, '0', '139', '', 'Eastern Plaguelands: Northpass Tower progressing, Horde'),
(2366, 0, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower contested, Alliance'),
(2367, 0, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower contested, Horde'),
(2368, 0, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower progressing, Alliance'),
(2369, 0, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower progressing, Horde'),
(2370, 0, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower Alliance'),
(2371, 0, '0', '139', '', 'Eastern Plaguelands: Plaguewood Tower Horde'),
(2372, 0, '0', '139', '', 'Eastern Plaguelands: Northpass Tower Alliance'),
(2373, 0, '0', '139', '', 'Eastern Plaguelands: Northpass Tower Horde'),
(2374, 0, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower contested, Alliance'),
(2375, 0, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower contested, Horde'),
(2376, 0, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower progressing, Alliance'),
(2377, 0, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower progressing, Horde'),
(2378, 0, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower Alliance'),
(2379, 0, '0', '139', '', 'Eastern Plaguelands: Crown Guard Tower Horde');

-- Crown Guard Tower graveyard (until now open to everybody) and the flights of the Plaguewood Tower: only for the side that holds the tower
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 27 AND `SourceGroup` = 139 AND `SourceEntry` = 927;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 7379;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(27, 139, 927, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - Alliance'),
(27, 139, 927, 0, 0, 11, 0, 2378, 1, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - tower Alliance'),
(27, 139, 927, 0, 1, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - Alliance'),
(27, 139, 927, 0, 1, 11, 0, 2376, 1, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - tower progressing, Alliance'),
(27, 139, 927, 0, 2, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - Alliance'),
(27, 139, 927, 0, 2, 11, 0, 2374, 1, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - tower contested, Alliance'),
(27, 139, 927, 0, 3, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - Horde'),
(27, 139, 927, 0, 3, 11, 0, 2379, 1, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - tower Horde'),
(27, 139, 927, 0, 4, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - Horde'),
(27, 139, 927, 0, 4, 11, 0, 2377, 1, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - tower progressing, Horde'),
(27, 139, 927, 0, 5, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - Horde'),
(27, 139, 927, 0, 5, 11, 0, 2375, 1, 0, '', 0, 0, 0, '', 'Graveyard 927 (Crown Guard Tower) - tower contested, Horde'),
(15, 7379, 0, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - Alliance'),
(15, 7379, 0, 0, 0, 11, 0, 2370, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - tower Alliance'),
(15, 7379, 0, 0, 1, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - Alliance'),
(15, 7379, 0, 0, 1, 11, 0, 2368, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - tower progressing, Alliance'),
(15, 7379, 0, 0, 2, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - Alliance'),
(15, 7379, 0, 0, 2, 11, 0, 2366, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - tower contested, Alliance'),
(15, 7379, 0, 0, 3, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - Horde'),
(15, 7379, 0, 0, 3, 11, 0, 2371, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - tower Horde'),
(15, 7379, 0, 0, 4, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - Horde'),
(15, 7379, 0, 0, 4, 11, 0, 2369, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - tower progressing, Horde'),
(15, 7379, 0, 0, 5, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - Horde'),
(15, 7379, 0, 0, 5, 11, 0, 2367, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Northpass Tower - tower contested, Horde'),
(15, 7379, 1, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - Alliance'),
(15, 7379, 1, 0, 0, 11, 0, 2370, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - tower Alliance'),
(15, 7379, 1, 0, 1, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - Alliance'),
(15, 7379, 1, 0, 1, 11, 0, 2368, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - tower progressing, Alliance'),
(15, 7379, 1, 0, 2, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - Alliance'),
(15, 7379, 1, 0, 2, 11, 0, 2366, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - tower contested, Alliance'),
(15, 7379, 1, 0, 3, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - Horde'),
(15, 7379, 1, 0, 3, 11, 0, 2371, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - tower Horde'),
(15, 7379, 1, 0, 4, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - Horde'),
(15, 7379, 1, 0, 4, 11, 0, 2369, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - tower progressing, Horde'),
(15, 7379, 1, 0, 5, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - Horde'),
(15, 7379, 1, 0, 5, 11, 0, 2367, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Eastwall Tower - tower contested, Horde'),
(15, 7379, 2, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - Alliance'),
(15, 7379, 2, 0, 0, 11, 0, 2370, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - tower Alliance'),
(15, 7379, 2, 0, 1, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - Alliance'),
(15, 7379, 2, 0, 1, 11, 0, 2368, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - tower progressing, Alliance'),
(15, 7379, 2, 0, 2, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - Alliance'),
(15, 7379, 2, 0, 2, 11, 0, 2366, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - tower contested, Alliance'),
(15, 7379, 2, 0, 3, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - Horde'),
(15, 7379, 2, 0, 3, 11, 0, 2371, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - tower Horde'),
(15, 7379, 2, 0, 4, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - Horde'),
(15, 7379, 2, 0, 4, 11, 0, 2369, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - tower progressing, Horde'),
(15, 7379, 2, 0, 5, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - Horde'),
(15, 7379, 2, 0, 5, 11, 0, 2367, 1, 0, '', 0, 0, 0, '', 'William Kielar, flight to Crown Guard Tower - tower contested, Horde');

-- William Kielar's flights: his own Flight Path spells (taxi paths 494-496, free)
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 7379;
INSERT INTO `gossip_menu_option` (`MenuID`, `GossipOptionID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `Language`, `Flags`, `ActionMenuID`, `ActionPoiID`, `GossipNpcOptionID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `SpellID`, `OverrideIconID`, `VerifiedBuild`) VALUES
(7379, -1889024, 0, 0, 'Take me to Northpass Tower.', 13562, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 0),
(7379, -1889025, 1, 0, 'Take me to Eastwall Tower.', 13563, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 0),
(7379, -1889026, 2, 0, 'Take me to Crown Guard Tower.', 13564, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 0);

UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = 17209;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 17209 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `comment`) VALUES
(17209, 0, 0, 1, 62, 0, 100, 0, 7379, 0, 0, 0, 72, 0, 0, 0, 7, 'William Kielar - On Gossip Option 0 Selected - Close Gossip'),
(17209, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 134, 29931, 2, 0, 7, 'William Kielar - Linked - Invoker Cast Flight Path (Northpass Tower)'),
(17209, 0, 2, 3, 62, 0, 100, 0, 7379, 1, 0, 0, 72, 0, 0, 0, 7, 'William Kielar - On Gossip Option 1 Selected - Close Gossip'),
(17209, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 134, 29934, 2, 0, 7, 'William Kielar - Linked - Invoker Cast Flight Path (Eastwall Tower)'),
(17209, 0, 4, 5, 62, 0, 100, 0, 7379, 2, 0, 0, 72, 0, 0, 0, 7, 'William Kielar - On Gossip Option 2 Selected - Close Gossip'),
(17209, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 134, 29994, 2, 0, 7, 'William Kielar - Linked - Invoker Cast Flight Path (Crown Guard Tower)');

-- Eastwall patrol: says its line, rides to the Northpass Tower and stays there
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_ep_eastwall_patrol_leader' WHERE `entry` IN (17635, 17995);
DELETE FROM `creature_text` WHERE `CreatureID` IN (17635, 17995);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(17635, 0, 0, 'The Northpass tower needs our aid!  Once again, let us charge and do proud our liege!', 12, 0, 100, 0, 0, 0, 14746, 0, 'Lordaeron Commander - Spawned'),
(17995, 0, 0, 'The Northpass tower needs our aid!  Once again, let us charge and do proud our liege!', 12, 0, 100, 0, 0, 0, 14746, 0, 'Lordaeron Veteran - Spawned');
UPDATE `waypoint_path` SET `MoveType` = 1 WHERE `PathId` = 821763500;

DELETE FROM `creature` WHERE `guid` BETWEEN 84690000 AND 84690020;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(84690000, 17635, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2508.97, -4739.86, 94.2171, 2.2712, 900, 0, 0, 100, 2, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690001, 17647, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2507.61, -4743.622, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690002, 17647, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2512.908, -4739.156, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690003, 17647, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2510.377, -4747.735, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690004, 17647, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2516.494, -4742.579, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690010, 17995, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2508.97, -4739.86, 94.2171, 2.2712, 900, 0, 0, 100, 2, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690011, 17996, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2507.61, -4743.622, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690012, 17996, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2512.908, -4739.156, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690013, 17996, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2510.377, -4747.735, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690014, 17996, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2516.494, -4742.579, 94.2171, 2.2712, 900, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(84690020, 17209, 0, 139, 0, '0', 0, 0, 0, -1, 0, 0, 2987.5, -3049.11, 120.126, 5.75959, 300, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 84690000 AND 84690020;
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`) VALUES
(84690000, 821763500, 2410),
(84690001, 0, 2410),
(84690002, 0, 2410),
(84690003, 0, 2410),
(84690004, 0, 2410),
(84690010, 821763500, 10671),
(84690011, 0, 10671),
(84690012, 0, 10671),
(84690013, 0, 10671),
(84690014, 0, 10671);
DELETE FROM `creature_formations` WHERE `leaderGUID` IN (84690000, 84690010);
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`) VALUES
(84690000, 84690000, 0, 0, 515, 0, 0),
(84690000, 84690001, 4, 120, 515, 0, 0),
(84690000, 84690002, 4, 240, 515, 0, 0),
(84690000, 84690003, 8, 150, 515, 0, 0),
(84690000, 84690004, 8, 210, 515, 0, 0),
(84690010, 84690010, 0, 0, 515, 0, 0),
(84690010, 84690011, 4, 120, 515, 0, 0),
(84690010, 84690012, 4, 240, 515, 0, 0),
(84690010, 84690013, 8, 150, 515, 0, 0),
(84690010, 84690014, 8, 210, 515, 0, 0);

-- Northpass Tower: Curing Shrine (Lordaeron's Blessing 30238), one for each side
DELETE FROM `gameobject` WHERE `guid` IN (84690000, 84690001);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(84690000, 181682, 0, 139, 0, '0', 0, 0, 0, -1, 3167.72, -4355.91, 138.785, 1.69297, 0, 0, 0.748956, 0.66262, 180, 255, 1, '', NULL, 0),
(84690001, 181955, 0, 139, 0, '0', 0, 0, 0, -1, 3167.72, -4355.91, 138.785, 1.69297, 0, 0, 0.748956, 0.66262, 180, 255, 1, '', NULL, 0);

-- manual spawn groups, up while the side holds the tower
DELETE FROM `spawn_group_template` WHERE `groupId` BETWEEN 139001 AND 139005;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(139001, 'Eastern Plaguelands - Northpass Tower shrine, Alliance', 4),
(139002, 'Eastern Plaguelands - Northpass Tower shrine, Horde', 4),
(139003, 'Eastern Plaguelands - Eastwall Tower patrol, Alliance', 4),
(139004, 'Eastern Plaguelands - Eastwall Tower patrol, Horde', 4),
(139005, 'Eastern Plaguelands - Plaguewood Tower flight master', 4);
DELETE FROM `spawn_group` WHERE `groupId` BETWEEN 139001 AND 139005;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(139001, 1, 84690000),
(139002, 1, 84690001),
(139003, 0, 84690000),
(139003, 0, 84690001),
(139003, 0, 84690002),
(139003, 0, 84690003),
(139003, 0, 84690004),
(139004, 0, 84690010),
(139004, 0, 84690011),
(139004, 0, 84690012),
(139004, 0, 84690013),
(139004, 0, 84690014),
(139005, 0, 84690020);
