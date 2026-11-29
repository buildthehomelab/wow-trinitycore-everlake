-- Karrz 0.1.40 world data the PTR lacks, row by row.
-- From Karrz1/ForeverCore 0.1.40 (fed11fd515), GPL-3.0, checked against the PTR world on 2026-11-29. Karrz's world files
-- rewrite rows by key (delete, then insert), and most of what these files rewrite we already have (some of it Everlake's own
-- data that Karrz imported), so only rows whose key the PTR does not have are taken, with the update rows below that still
-- change something here. Karrz's sources are named in each of his files (EG Link live quest records, Questie play traces,
-- Wowhead WoW Forever pages, live captures).
-- Built from: 2026_11_22_20/22 (Kirin Tor dungeon quests), 2026_11_22_36/38 (Ta'shkal), 2026_11_22_80/83/91 and 2026_11_25_40
-- (missing Forever quests 1-4), 2026_11_25_41 (held quests kit A), 2026_11_23_32 (recipe sources), 2026_11_23_33 (Barkskin Burrow),
-- 2026_11_24_34 (Bloodmaster's Ring), 2026_11_24_40 (dungeon quests), 2026_11_24_70 (Krol'dok No More!), 2026_11_25_42 (Forsaken
-- paladin steed), 2026_11_24_33 and 2026_11_27_50 (pet abilities), 2026_11_24_83 (live object templates), 2026_11_24_90 (hand-placed
-- quest objects), 2026_11_24_95 and 2026_11_24_97, 2026_11_22_43.
-- What is in it:
--  * two quests the PTR lacks entirely: 93925 and 96602, with their givers' links, objectives, levels, money and texts;
--  * quest_template_addon rows for 242 quests the PTR has but with no addon row (chains, breadcrumbs, exclusive groups);
--  * Krol'dok No More! (94969): Marcus Tilwell 259253 (template, spawn beside Slavecrusher Grox, lines, giver and ender; script
--    classic_npc_kds_marcus_tilwell is in the core part of this port);
--  * Bloodmaster's Ring: the six champion quests' objectives, the Bloodmaster's event script and its conditions;
--  * 85 object templates from the live client cache, the creatures and models the PTR lacks, 18 pet ability rows;
--  * spawns only for creatures with no spawn at all here (never a second set beside ours: 9 of Karrz's 1,000-odd quest spawns).
-- Left out: everything keyed the same as ours (we keep ours), quest text rewrites, Karrz's spawns of creatures and objects we
-- already spawn, loot rows for creatures that already have loot here (one row added: 260237, which nothing here dropped).
-- Loot rows are deleted by exact key before they are inserted; everything else is INSERT IGNORE. Safe to run again.

-- creature_model_info
INSERT IGNORE INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(115693,0.697,2,0,-1),
(119063,0.698,3,0,-1),
(144792,0.306,1.5,0,-1),
(146443,0.306,1.5,0,-1);
INSERT IGNORE INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(131805,2,3,0,-1),
(142443,0.383,1.5,0,-1),
(145458,0.306,1.5,0,-1);
INSERT IGNORE INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(121807,0.306,1.5,0,0);

-- creature_template
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(255669,0,0,'Virulent Blood of Agamaggan',NULL,NULL,NULL,NULL,0,0,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,10,0,'',0,1,0,0,0,0,1,0,0,'',NULL,-1);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(262049,0,0,'Spirit of the Stag',NULL,NULL,NULL,NULL,0,0,35,0,1,1.14286,1,0,0,2000,2000,1,1,1,33555200,2048,0,0,0,1,0,'',0,1,0,0,0,0,1,0,128,'',NULL,-1);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(262689,0,0,'Ravasaur Juvenile',NULL,NULL,NULL,NULL,0,0,16,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,11,0,1,0,'SmartAI',0,1,0,0,0,0,1,0,0,'',NULL,-1),
(262696,0,0,'Ravasaur Juvenile',NULL,NULL,NULL,NULL,0,0,16,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,11,0,1,0,'SmartAI',0,1,0,0,0,0,1,0,0,'',NULL,-1);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(259253,0,0,'Marcus Tilwell',NULL,NULL,NULL,NULL,0,0,35,2,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,7,0,'',0,1,0,0,0,0,1,0,0,'classic_npc_kds_marcus_tilwell',NULL,0);

-- creature_template_difficulty
INSERT IGNORE INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `TypeFlags3`, `LootID`, `PickPocketLootID`, `SkinLootID`, `GoldMin`, `GoldMax`, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, `VerifiedBuild`) VALUES
(255669,0,0,0,0,0,2,1,1,1,0,0,0,0,255669,0,0,0,0,0,0,0,0,0,0,0,0,-1);
INSERT IGNORE INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `TypeFlags3`, `LootID`, `PickPocketLootID`, `SkinLootID`, `GoldMin`, `GoldMax`, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, `VerifiedBuild`) VALUES
(262049,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1);
INSERT IGNORE INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `TypeFlags3`, `LootID`, `PickPocketLootID`, `SkinLootID`, `GoldMin`, `GoldMax`, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, `VerifiedBuild`) VALUES
(262689,0,0,0,0,0,1,1,1,1,0,0,0,0,262689,0,0,500,1300,0,0,0,0,0,0,0,0,-1),
(262696,0,0,0,0,0,1,1,1,1,0,0,0,0,262696,0,0,500,1300,0,0,0,0,0,0,0,0,-1);
INSERT IGNORE INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `TypeFlags3`, `LootID`, `PickPocketLootID`, `SkinLootID`, `GoldMin`, `GoldMax`, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, `VerifiedBuild`) VALUES
(259253,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0);

-- creature_template_model
INSERT IGNORE INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(255669,0,4754,1,1,-1);
INSERT IGNORE INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(262049,0,11686,1,1,-1),
(264570,1,145458,1,1,-1);
INSERT IGNORE INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(262689,0,11316,1,1,-1),
(262696,0,143345,1,1,-1);
INSERT IGNORE INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(259253,0,139863,1,1,0);

-- creature_classic_level
INSERT IGNORE INTO `creature_classic_level` (`entry`, `level_min`, `level_max`) VALUES
(255669,42,42);
INSERT IGNORE INTO `creature_classic_level` (`entry`, `level_min`, `level_max`) VALUES
(262049,60,60);
INSERT IGNORE INTO `creature_classic_level` (`entry`, `level_min`, `level_max`) VALUES
(262689,58,59),
(262696,58,59);
INSERT IGNORE INTO `creature_classic_level` (`entry`, `level_min`, `level_max`) VALUES
(255892,42,42),
(257056,41,41),
(258491,42,42),
(258595,44,44),
(258626,43,43);
INSERT IGNORE INTO `creature_classic_level` (`entry`, `level_min`, `level_max`) VALUES
(259253,42,42);

-- creature_classic_stats
INSERT IGNORE INTO `creature_classic_stats` (`entry`, `health_multiplier`, `mana_multiplier`, `armor_multiplier`, `damage_multiplier`, `damage_variance`) VALUES
(268231,1,1,1,1,0.14);

-- creature_text
INSERT IGNORE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(259253,0,0,'Right behind you, $n. Let\'s get out of this pit before more of them turn up.',12,7,100,0,0,0,0,0,0,'Marcus Tilwell - escort start (ours)'),
(259253,1,0,'Watch out, they\'re on us!',12,7,100,0,0,0,0,0,0,'Marcus Tilwell - attacked on the way (ours)'),
(259253,2,0,'Fresh air at last! I owe you one, $n. Speak to me before I slip away.',12,7,100,0,0,0,0,0,0,'Marcus Tilwell - safe at the entrance (ours)');

-- creature
INSERT IGNORE INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(47610189,255669,1,0,0,'0',0,0,0,-1,0,0,-4692.3,-2327,97.98,0,300,0,0,NULL,0,NULL,NULL,NULL,NULL,'',NULL,-1);
INSERT IGNORE INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(47611025,262689,1,0,0,'0',0,0,0,-1,0,0,-5673.6,-1112.6,10.32,0.7,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1),
(47611026,262689,1,0,0,'0',0,0,0,-1,0,0,-5624.5,-1370.2,41.15,2,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1),
(47611027,262689,1,0,0,'0',0,0,0,-1,0,0,-5698.1,-1591,38.1,3.3,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1),
(47611028,262689,1,0,0,'0',0,0,0,-1,0,0,-5722.7,-1591,37.1,4.6,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1),
(47611029,262696,1,0,0,'0',0,0,0,-1,0,0,-5771.7,-707.8,38.28,0.7,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1),
(47611030,262696,1,0,0,'0',0,0,0,-1,0,0,-5747.2,-928.6,21.15,2,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1),
(47611031,262696,1,0,0,'0',0,0,0,-1,0,0,-5575.5,-1039,10.42,3.3,300,5,0,NULL,1,NULL,NULL,NULL,NULL,'',NULL,-1);
INSERT IGNORE INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(48159000,259253,3039,0,0,'1,201',0,0,0,-1,0,0,-7501.4,-3857.13,126.12,5.34,300,0,0,100,0,NULL,NULL,NULL,NULL,'',NULL,0);

-- gameobject_template
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(422502,5,87772,'Bellows Fire','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,70938),
(441909,2,90460,'Head of the Obliterator','','','',3,0,29142,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(441944,5,340,'Iodax Platform','','','',10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(613713,9,116795,'Evenshade\'s Journal','','','',1,10303,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(616031,3,117383,'Journal Page','','','',1,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,4099,0,0,0,0,0,0,0,0,0,137352,0,0,0,1,5841,1,'','',NULL,71037),
(625598,5,424,'Seed of the World Tree','','','',2.25,0,0,0,0,0,0,134906,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,70938),
(626738,8,199,'Firewood','','','',0.842734,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(626739,8,199,'Firewood','','','',0.841472,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629216,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629234,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629235,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629236,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629237,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629238,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629239,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629240,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629241,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629242,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(629244,8,201,'Brazier','','','',1,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(630546,5,6450,'Instance Portal','','','',4,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(631331,8,366,'Brazier','','','',1.36727,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(631332,8,366,'Brazier','','','',1.50858,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(631333,8,5974,'Bonfire','','','',1.0387,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(631334,8,408,'Bonfire','','','',1.35566,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(631335,8,4611,'Campfire','','','',0.935587,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(639864,8,408,'Bonfire','','','',1.35566,4,5,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(639974,5,293,'Pile of Bones','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(640069,0,4653,'Door','','','',1.25,0,0,3000,0,0,0,0,134906,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(649337,1,295,'Portcullis Lever','','','',1.1,0,0,30000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(649370,8,344,'Freshwater Spout','','','',0.75,2329,10,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5841,1,'','',NULL,71037),
(657389,3,357,'Grave Moss','gatherherbs','','',1.5,4522,1424,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,158458,0,0,4097,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5841,1,'','',NULL,71037),
(657400,3,2311,'Blindweed','gatherherbs','','',2.25,4522,6152,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,158458,0,0,4097,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5841,1,'','',NULL,71037),
(659813,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659814,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659815,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659825,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659831,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659848,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659851,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659852,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(659854,8,867,'Bonfire','','','',1.21,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(667664,5,128427,'Explorers\' League Banner','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(667721,8,9684,'Forge','','','',1.39941,3,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(667722,8,126947,'Anvil','','','',2,1,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(667776,8,9684,'Forge','','','',1.39941,1,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(667777,8,126947,'Anvil','','','',2,1,10,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(671148,3,128939,'Shed Dark Dragonscale','','','',1,4502,142802,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5841,1,'','',NULL,71037),
(673061,5,129433,'Druid of the Claw Statue','','','',1.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,70938),
(678183,8,2150,'Spell Focus','','','',1,2331,50,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,70938),
(690197,5,5263,'Wreath','','','',0.3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(694013,8,216,'Cauldron','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(694015,8,200,'Bonfire','','','',0.8,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(694016,8,200,'Bonfire','','','',0.8,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(694018,8,867,'Bonfire','','','',1.5,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(694021,8,200,'Bonfire','','','',1,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701648,8,732,'Bonfire','','','',1,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701649,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701650,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701656,0,124626,'Guard Tower Portcullis','','','',2.01,0,4338,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701659,23,5494,'Meeting Stone','','','',1,1,60,16842,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7420,10,'','',NULL,71037),
(701662,8,200,'Bonfire','','','',1,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701664,8,2470,'Forge','','','',0.541973,3,10,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701667,8,216,'Cauldron','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701668,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701670,8,216,'Cauldron','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701671,0,124626,'Krol\'dok Gate','','','',2.04,0,4338,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701673,8,867,'Bonfire','','','',1,4,10,2061,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701675,8,396,'Campfire','','','',2.01,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701679,8,216,'Cauldron','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701680,8,732,'Bonfire','','','',1,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701685,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701686,8,216,'Cauldron','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701687,8,192,'Campfire','','','',1,4,8,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701688,8,126947,'Anvil','','','',2,1,10,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701689,8,396,'Campfire','','','',2.01,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(701691,3,235,'Pillar of Amethyst','','','',1,67,2416,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(702307,8,366,'Brazier','','','',1.5498,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(702308,8,366,'Brazier','','','',1.5498,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(702309,8,366,'Brazier','','','',1.34961,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(706507,5,5259,'Festive Gift','','','',0.75,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(706508,5,5256,'Festive Gift','','','',0.75,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(706509,5,5258,'Festive Gift','','','',0.75,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(706511,5,5454,'Rope Line Pole','','','',1.35,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,71037),
(717598,5,135685,'Collision [DNT]','','','',0.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,181,1,'','',NULL,71037),
(718981,5,135685,'Collision [DNT]','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,181,1,'','',NULL,71037);

-- quest_template
INSERT IGNORE INTO `quest_template` (`ID`, `QuestType`, `QuestPackageID`, `ContentTuningID`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardXPMultiplier`, `RewardMoneyDifficulty`, `RewardMoneyMultiplier`, `RewardBonusMoney`, `RewardDisplaySpell1`, `RewardDisplaySpell2`, `RewardDisplaySpell3`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `RewardArtifactXPDifficulty`, `RewardArtifactXPMultiplier`, `RewardArtifactCategoryID`, `Flags`, `FlagsEx`, `FlagsEx2`, `FlagsEx3`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemDisplayID1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemDisplayID2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemDisplayID3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemDisplayID4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemDisplayID5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `RewardChoiceItemDisplayID6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardArenaPoints`, `RewardSkillLineID`, `RewardNumSkillUps`, `PortraitGiver`, `PortraitGiverMount`, `PortraitGiverModelSceneID`, `PortraitTurnIn`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionCapIn1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionCapIn2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionCapIn3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionCapIn4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `RewardFactionCapIn5`, `RewardFactionFlags`, `RewardCurrencyID1`, `RewardCurrencyQty1`, `RewardCurrencyID2`, `RewardCurrencyQty2`, `RewardCurrencyID3`, `RewardCurrencyQty3`, `RewardCurrencyID4`, `RewardCurrencyQty4`, `AcceptedSoundKitID`, `CompleteSoundKitID`, `AreaGroupID`, `TimeAllowed`, `AllowableRaces`, `Expansion`, `ManagedWorldStateID`, `QuestSessionBonus`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `PortraitGiverText`, `PortraitGiverName`, `PortraitTurnInText`, `PortraitTurnInName`, `QuestCompletionLog`, `ResetByScheduler`, `VerifiedBuild`, `RewardFavor`) VALUES
(93925,0,0,0,361,0,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2747,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,18446744073709551615,0,0,0,'Beads for Brerufa','','','',NULL,NULL,NULL,NULL,'',0,70938,0);
INSERT IGNORE INTO `quest_template` (`ID`, `QuestType`, `QuestPackageID`, `ContentTuningID`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardXPMultiplier`, `RewardMoneyDifficulty`, `RewardMoneyMultiplier`, `RewardBonusMoney`, `RewardDisplaySpell1`, `RewardDisplaySpell2`, `RewardDisplaySpell3`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `RewardArtifactXPDifficulty`, `RewardArtifactXPMultiplier`, `RewardArtifactCategoryID`, `Flags`, `FlagsEx`, `FlagsEx2`, `FlagsEx3`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemDisplayID1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemDisplayID2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemDisplayID3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemDisplayID4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemDisplayID5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `RewardChoiceItemDisplayID6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardArenaPoints`, `RewardSkillLineID`, `RewardNumSkillUps`, `PortraitGiver`, `PortraitGiverMount`, `PortraitGiverModelSceneID`, `PortraitTurnIn`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionCapIn1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionCapIn2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionCapIn3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionCapIn4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `RewardFactionCapIn5`, `RewardFactionFlags`, `RewardCurrencyID1`, `RewardCurrencyQty1`, `RewardCurrencyID2`, `RewardCurrencyQty2`, `RewardCurrencyID3`, `RewardCurrencyQty3`, `RewardCurrencyID4`, `RewardCurrencyQty4`, `AcceptedSoundKitID`, `CompleteSoundKitID`, `AreaGroupID`, `TimeAllowed`, `AllowableRaces`, `Expansion`, `ManagedWorldStateID`, `QuestSessionBonus`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `PortraitGiverText`, `PortraitGiverName`, `PortraitTurnInText`, `PortraitTurnInName`, `QuestCompletionLog`, `ResetByScheduler`, `VerifiedBuild`, `RewardFavor`) VALUES
(96602,0,0,0,16560,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2740,5,15000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,18446744073709551615,0,0,0,'More Unstable Magic','','','',NULL,NULL,NULL,NULL,'',0,71037,0);

-- quest_objectives
INSERT IGNORE INTO `quest_objectives` (`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `ConditionalAmount`, `Flags`, `Flags2`, `ProgressBarWeight`, `ParentObjectiveID`, `Visible`, `Description`, `VerifiedBuild`) VALUES
(467991,93925,1,0,3,263439,8,0,0,0,0,0,1,NULL,70938);
INSERT IGNORE INTO `quest_objectives` (`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `ConditionalAmount`, `Flags`, `Flags2`, `ProgressBarWeight`, `ParentObjectiveID`, `Visible`, `Description`, `VerifiedBuild`) VALUES
(29945001,94670,0,0,0,257056,1,0,0,0,0,0,1,'Buzzbeak defeated',71037),
(29945002,94739,0,0,0,258491,1,0,0,0,0,0,1,'Kronk defeated',71037),
(29945003,94962,0,0,0,255892,1,0,0,0,0,0,1,'Bonegnaw defeated',71037),
(29945004,94964,0,0,0,258626,1,0,0,0,0,0,1,'Mog\'thar defeated',71037),
(29945005,94965,0,0,0,258595,1,0,0,0,0,0,1,'Snufflesnout defeated',71037),
(29945006,95063,0,0,0,257059,1,0,0,0,0,0,1,'Chub\'chob defeated',71037);
INSERT IGNORE INTO `quest_objectives` (`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `ConditionalAmount`, `Flags`, `Flags2`, `ProgressBarWeight`, `ParentObjectiveID`, `Visible`, `Description`, `VerifiedBuild`) VALUES
(473684,96602,1,0,0,274964,5,0,0,0,0,0,1,NULL,71037);

-- quest_template_addon
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(96770,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97130,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(92065,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92070,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94973,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95283,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95309,0,0,0,95285,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96602,0,0,0,96603,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96603,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96772,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(99187,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(96773,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96800,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97173,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(78143,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(78823,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(79096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(79624,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(86616,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(87295,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(87494,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(88807,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(88857,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(90487,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(90865,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91755,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91770,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(91883,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92020,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(92171,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92317,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92519,0,0,0,97539,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92533,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92743,0,0,0,1369,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92842,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92844,0,0,0,92841,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92859,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92960,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93197,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(93406,0,0,0,93197,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93546,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(93604,0,0,0,93601,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93644,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93773,0,0,0,95006,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93925,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94615,0,0,0,94613,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94669,0,0,0,94668,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94727,0,0,0,94680,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94733,0,0,0,94964,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94734,0,0,0,94733,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94737,0,0,0,94734,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94885,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94887,0,0,0,94885,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94891,0,0,0,94890,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94892,0,0,0,94887,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94893,0,0,0,94892,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94974,0,0,0,94973,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94981,0,0,0,94980,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94997,0,0,0,94983,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94998,0,0,0,94997,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95026,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95296,0,0,0,95294,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95312,0,0,0,95383,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95317,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95318,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95320,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95321,0,0,0,95312,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95322,0,0,0,95295,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95325,0,0,0,95322,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95326,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95383,0,0,0,95296,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95384,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95418,0,0,0,95427,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95420,0,0,0,95418,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95427,0,0,0,95601,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95472,0,0,0,95321,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95534,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95766,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95793,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95926,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95975,0,0,0,95957,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95986,0,0,0,95984,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96010,0,0,0,92914,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96026,0,0,0,95183,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96104,0,0,0,96103,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96105,0,0,0,96104,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96108,0,0,0,96107,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96109,0,0,0,96108,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96131,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96145,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97170,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97203,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97319,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97331,0,0,0,97329,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(98325,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(99258,0,0,0,99257,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(92914,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93341,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93430,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93787,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94668,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94768,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94968,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94972,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94975,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95124,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95183,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95261,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95295,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95425,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95748,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95770,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95955,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96078,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97196,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97328,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97329,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97884,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(98069,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(99257,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(86577,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(89001,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(89228,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91737,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91952,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93226,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93394,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94890,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94894,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94925,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94982,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94983,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94984,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95267,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95562,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95613,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95788,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95799,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95928,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96075,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96083,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96126,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96609,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97047,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97197,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97198,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97332,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(98192,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(98233,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(92066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92343,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92344,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95454,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95775,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95787,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96337,0,0,0,96335,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(78830,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(79229,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(79677,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(86615,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(86620,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(88812,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(89013,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92008,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92594,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92817,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92846,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92878,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93827,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94504,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94930,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95123,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95194,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95426,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95663,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96082,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96771,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97453,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97534,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97617,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97663,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(98094,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(98203,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(94670,0,0,0,94669,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94739,0,0,0,94670,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94962,0,0,0,94739,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94964,0,0,0,94962,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94965,0,0,0,94737,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95063,0,0,0,94965,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(86746,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(87492,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91754,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91794,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(91923,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92011,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92017,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92335,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92500,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92612,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(92847,0,0,0,92844,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92872,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(93407,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93422,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93759,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(94858,0,0,0,94829,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95319,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95378,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95380,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95568,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95569,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95611,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96084,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96262,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96302,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96616,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96796,0,0,0,94479,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96971,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96979,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(96991,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,''),
(97327,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97490,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97536,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(91608,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92433,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(97119,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(91697,0,0,0,93831,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(92111,0,0,0,91696,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93825,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93826,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93830,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93831,0,0,0,92111,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93832,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93833,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93834,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(93952,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95107,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(95273,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96666,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,''),
(96830,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'');
INSERT IGNORE INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `ScriptName`) VALUES
(94969,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,'');

-- quest_classic_level
INSERT IGNORE INTO `quest_classic_level` (`ID`, `QuestLevel`, `MinLevel`, `MaxLevel`) VALUES
(93925,57,54,0);
INSERT IGNORE INTO `quest_classic_level` (`ID`, `QuestLevel`, `MinLevel`, `MaxLevel`) VALUES
(96602,58,48,0);

-- quest_template_classic_level
INSERT IGNORE INTO `quest_template_classic_level` (`ID`, `LevelType`, `QuestLevel`) VALUES
(78143,2,20),
(79096,2,20),
(93925,2,57);
INSERT IGNORE INTO `quest_template_classic_level` (`ID`, `LevelType`, `QuestLevel`) VALUES
(96602,2,58);
INSERT IGNORE INTO `quest_template_classic_level` (`ID`, `LevelType`, `QuestLevel`) VALUES
(94971,2,40),
(97022,2,40);

-- quest_classic_money
INSERT IGNORE INTO `quest_classic_money` (`ID`, `RewardMoney`, `RewardMoneyMaxLevel`) VALUES
(92914,3000,0);
INSERT IGNORE INTO `quest_classic_money` (`ID`, `RewardMoney`, `RewardMoneyMaxLevel`) VALUES
(88812,16783,0);
INSERT IGNORE INTO `quest_classic_money` (`ID`, `RewardMoney`, `RewardMoneyMaxLevel`) VALUES
(78823,2500,0),
(93644,6500,0);
INSERT IGNORE INTO `quest_classic_money` (`ID`, `RewardMoney`, `RewardMoneyMaxLevel`) VALUES
(96602,6500,0);
INSERT IGNORE INTO `quest_classic_money` (`ID`, `RewardMoney`, `RewardMoneyMaxLevel`) VALUES
(95262,13919,0),
(95454,13919,0);

-- quest_offer_reward
INSERT IGNORE INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(93925,0,0,0,0,0,0,0,0,'Thank you, one of sturdy legs. Your efforts will be known amongst my tribe, $n!\n\nKnow this, I will take the beads as long as there is a need.',70938);
INSERT IGNORE INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(96666,0,0,0,0,0,0,0,0,'The more you work on our side, with ease will we give more for you to do.',70959);
INSERT IGNORE INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(96602,0,0,0,0,0,0,0,0,'Thank you for your service to the Kirin Tor. Your contributions are most welcome.',71037);
INSERT IGNORE INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(94969,0,0,0,0,0,0,0,0,'I really thought that was the end of me. Take this, it\'s the least I can do. And if anyone asks, you never saw me down there.',0);

-- quest_request_items
INSERT IGNORE INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(92594,0,0,0,0,'<You find the elf rummaging through a box of small engineering parts.>',71037),
(92846,0,0,0,0,'Take note of the color of their flesh and fur, $r. We will know if you kill any of ours, and such an act will not reflect kindly upon you.',71037);
INSERT IGNORE INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(93925,0,0,0,0,'You show strength, but trust comes slow. Some still watch with hard eyes. I can help you earn their nod.\n\nDeadwood wear cords strung with fine beads of rare earth, smooth stones, and hard gifts of the mountain. These beads mark rank in their tribe. Bring me these signs to prove your deeds.\n\nFor every eight beads you bring, your name will weigh more with us.\nGo now, and let the wood see your will.',70938),
(95318,0,0,0,0,'Ah, you\'ve returned.\n\n<Felflick cackles delightedly.>\n\nTell me, is the screaming I\'ve been hearing related to your little task I sent you to do?',71037);
INSERT IGNORE INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(96302,0,0,0,0,'This is an honorable task as much as it is a mandatory one. You are in no urgent need to rush towards it; in fact, thoughtful meditation beforehand quiets the soul. A focused will allows the ritual a stronger effect.',71037);
INSERT IGNORE INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(91697,0,0,0,0,'Have you met with Elder Pinespeaker, young one?',70959);

-- creature_queststarter
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(256978,93925,0);
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(252085,96602,0);
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(259253,94969,0);

-- creature_questender
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(256978,93925,0);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(252085,96602,0);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(259253,94969,0);

-- conditions
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17,0,1301234,0,0,2,0,276909,1,0,'',0,0,0,'','Lonely Lantern: needs a Corrupted Cat Figurine');
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22,1,257062,0,0,29,1,257056,60,0,'',1,0,0,'','Jezap: summon Buzzbeak only if none is up within 60 y of Jezap'),
(22,2,257062,0,0,29,1,258491,60,0,'',1,0,0,'','Jezap: summon Kronk only if none is up within 60 y of Jezap'),
(22,3,257062,0,0,29,1,255892,60,0,'',1,0,0,'','Jezap: summon Bonegnaw only if none is up within 60 y of Jezap'),
(22,4,257062,0,0,29,1,258626,60,0,'',1,0,0,'','Jezap: summon Mog\'thar only if none is up within 60 y of Jezap'),
(22,5,257062,0,0,29,1,258595,60,0,'',1,0,0,'','Jezap: summon Snufflesnout only if none is up within 60 y of Jezap');

-- smart_scripts
INSERT IGNORE INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(257062,0,0,0,'',19,0,100,0,94670,0,0,0,0,'',12,257056,4,60000,0,4,0,0,NULL,7,0,0,0,0,NULL,3,0,0,0,'Jezap Jinglesprocket - On quest 94670 accepted - Summon Buzzbeak on the invoker'),
(257062,0,1,0,'',19,0,100,0,94739,0,0,0,0,'',12,258491,4,60000,0,4,0,0,NULL,7,0,0,0,0,NULL,3,0,0,0,'Jezap Jinglesprocket - On quest 94739 accepted - Summon Kronk on the invoker'),
(257062,0,2,0,'',19,0,100,0,94962,0,0,0,0,'',12,255892,4,60000,0,4,0,0,NULL,7,0,0,0,0,NULL,3,0,0,0,'Jezap Jinglesprocket - On quest 94962 accepted - Summon Bonegnaw on the invoker'),
(257062,0,3,0,'',19,0,100,0,94964,0,0,0,0,'',12,258626,4,60000,0,4,0,0,NULL,7,0,0,0,0,NULL,3,0,0,0,'Jezap Jinglesprocket - On quest 94964 accepted - Summon Mog\'thar on the invoker'),
(257062,0,4,0,'',19,0,100,0,94965,0,0,0,0,'',12,258595,4,60000,0,4,0,0,NULL,7,0,0,0,0,NULL,3,0,0,0,'Jezap Jinglesprocket - On quest 94965 accepted - Summon Snufflesnout on the invoker'),
(257062,0,5,0,'',19,0,100,0,95063,0,0,0,0,'',12,257059,4,60000,0,4,0,0,NULL,7,0,0,0,0,NULL,3,0,0,0,'Jezap Jinglesprocket - On quest 95063 accepted - Summon Chub\'chob on the invoker');

-- creature_loot_template
DELETE FROM `creature_loot_template` WHERE (`Entry`,`ItemType`,`Item`) IN ((255669,0,260237));
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255669,0,260237,87,1,1,0,1,1,'quest 93604');

-- gameobject_loot_template
DELETE FROM `gameobject_loot_template` WHERE (`Entry`,`ItemType`,`Item`) IN ((607122,0,255656),(607123,0,255657));
INSERT INTO `gameobject_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(607122,0,255656,100,1,1,0,1,1,'quest item'),
(607123,0,255657,100,1,1,0,1,1,'quest item');

-- pickpocketing_loot_template
DELETE FROM `pickpocketing_loot_template` WHERE (`Entry`,`ItemType`,`Item`) IN ((252096,0,3928),(252096,0,5430),(252096,0,8952),(252116,0,5430),(252116,0,8952));
INSERT INTO `pickpocketing_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(252096,0,3928,3.26,0,1,0,1,1,'Wowhead Forever 3/92'),
(252096,0,5430,6.52,0,1,0,1,1,'Wowhead Forever 6/92'),
(252096,0,8952,5.43,0,1,0,1,1,'Wowhead Forever 5/92'),
(252116,0,5430,8.42,0,1,0,1,1,'Wowhead Forever 8/95'),
(252116,0,8952,6.32,0,1,0,1,1,'Wowhead Forever 6/95');

-- classic_pet_tame_spell
INSERT IGNORE INTO `classic_pet_tame_spell` (`CreatureEntry`, `SpellId`) VALUES
(5272,1264498),
(7446,1264502),
(8956,1264498);
INSERT IGNORE INTO `classic_pet_tame_spell` (`CreatureEntry`, `SpellId`) VALUES
(1781,1265843),
(4040,1265843),
(4263,1265843),
(4378,1265880),
(4415,1265880),
(4725,1265902),
(10359,1265843),
(262037,1264480),
(263380,1264929),
(270664,1265880),
(272342,1264482),
(272384,1264930),
(272386,1265042),
(272392,1265904),
(277881,1264479);

-- Karrz's updates in the same files that still change something here (each only from the old value).
-- 2026_11_22_91_world_forever_missing_forever_quests_3
UPDATE `gameobject_template` SET `Data1`=607122 WHERE `entry`=607122 AND `Data1`=0;
-- 2026_11_22_91_world_forever_missing_forever_quests_3
UPDATE `gameobject_template` SET `Data1`=607123 WHERE `entry`=607123 AND `Data1`=0;
-- 2026_11_23_32_world_forever_issue389_recipe_sources
UPDATE `creature_template` SET `faction`=29 WHERE `entry` IN (244511,244512) AND `faction` IN (12,35);
-- 2026_11_23_33_world_forever_barkskin_burrow_chain
UPDATE `creature_template` SET `faction`=16 WHERE `entry`=252063 AND `faction`=7;
-- 2026_11_23_33_world_forever_barkskin_burrow_chain
UPDATE `creature_template` SET `faction`=16 WHERE `entry`=252116 AND `faction`=7;
-- 2026_11_23_33_world_forever_barkskin_burrow_chain
UPDATE `creature_template` SET `faction`=29 WHERE `entry`=266802 AND `faction`=14;
-- 2026_11_23_33_world_forever_barkskin_burrow_chain
UPDATE `quest_template` SET `AllowableRaces`=12261800583900083122 WHERE `ID`=96830;
-- 2026_11_24_34_world_forever_bloodmasters_ring
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (257062,257059);
-- 2026_11_24_40_world_forever_dungeon_quests
UPDATE `creature_loot_template` SET `Chance`=100, `Comment`='Varrox Bleakhoof: Head of Varrox Bleakhoof (Blackmaw Reclamation), party loot, every kill while on the quest' WHERE `Entry`=247234 AND `Item`=249692;
-- 2026_11_24_97_world_forever_kargra_loot
UPDATE `creature_template_difficulty` SET `GoldMin`=117, `GoldMax`=351 WHERE `Entry`=256892 AND `DifficultyID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=79008 WHERE `ID`=79192 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=79229 WHERE `ID`=79235 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=92458 WHERE `ID`=92459 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=92514 WHERE `ID`=92517 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=92743 WHERE `ID`=92841 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=94615 WHERE `ID`=94617 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=94925 WHERE `ID`=94928 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=94928 WHERE `ID`=95288 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=96638 WHERE `ID`=96101 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=96408 WHERE `ID`=96392 AND `PrevQuestID`=0;
-- 2026_11_25_40_world_forever_missing_forever_quests_4
UPDATE `quest_template_addon` SET `PrevQuestID`=286 WHERE `ID`=98189 AND `PrevQuestID` IN (0,285);
-- 2026_11_25_41_world_forever_held_quests_kit_a
UPDATE `gameobject_template` SET `Data1`=622001 WHERE `entry`=622001 AND `Data1`=0;
-- 2026_11_22_43_world_forever_fdb_vendor_items: the one row of 22 the PTR lacks (guarded: only while the vendor exists)
DELETE FROM `npc_vendor` WHERE `entry`=256728 AND `item`=274977 AND `ExtendedCost`=0 AND `type`=1;
INSERT INTO `npc_vendor` (`entry`,`slot`,`item`,`maxcount`,`incrtime`,`ExtendedCost`,`type`,`BonusListIDs`,`PlayerConditionID`,`IgnoreFiltering`,`VerifiedBuild`) SELECT 256728,200,274977,0,0,0,1,NULL,0,0,0 FROM `creature_template` WHERE `entry`=256728;
-- 2026_11_25_41_world_forever_held_quests_kit_a: the Discarded Doll's quest item (its loot id is set just above)
DELETE l FROM `gameobject_loot_template` l JOIN `gameobject_template` g ON g.`Data1`=l.`Entry` WHERE g.`entry`=622001 AND l.`ItemType`=0 AND l.`Item`=266251;
INSERT INTO `gameobject_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) SELECT `Data1`,0,266251,100,1,1,0,1,1,'quest 94858' FROM `gameobject_template` WHERE `entry`=622001 AND `type`=3 AND `Data1`>0;
