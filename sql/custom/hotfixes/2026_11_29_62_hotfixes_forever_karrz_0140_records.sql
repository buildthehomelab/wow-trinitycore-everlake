-- Karrz 0.1.40: hotfix records the PTR lacks.
-- From Karrz1/ForeverCore 0.1.40 (fed11fd515), GPL-3.0: his hotfix files of 21-28 November (live sniffs and client cache
-- answers 1121b, 1122, 1122c; Blizzard's live pushes 114199-114448; late live records 113071-114101; the Nightclaw
-- quartermaster's reputation condition; Manifest Clerk Philmor's greeting text).
-- Karrz's files delete records by ID across every build, then insert his copy. The PTR already has most of these records,
-- many of them on build 71091 (our own live push import), so only records whose ID the PTR does not have at all are taken,
-- each with its own valid (Status 1) hotfix_data rows. Left out, as in 0.1.39:
--  * every record the PTR has, on any build (Karrz's 71139 copies of records we have on 71091 included: our push import
--    brings Blizzard's newer pushes itself);
--  * hotfix_blob rows and hotfix_data rows that are blobs, removals or invalid (Status 2 and 3), and the hotfix_data rows of
--    records we keep;
--  * locale rows (item_sparse_locale, spell_name_locale, broadcast_text_locale): the realm runs the English client;
--  * value-only updates of records we have (Molten Core tier 1 single push, Renewal Gift, Escape Plan range: the last is ours,
--    2026_11_24_81).
-- hotfix_data ids 2105600-2107193 were free on the PTR. INSERT IGNORE throughout: safe to run again.

-- 2026_11_21_12_hotfixes_forever_live_sniffs_1121b
INSERT IGNORE INTO `broadcast_text` (`Text`, `Text1`, `ID`, `LanguageID`, `ConditionID`, `EmotesID`, `Flags`, `ChatBubbleDurationMs`, `VoiceOverPriorityID`, `SoundKitID1`, `SoundKitID2`, `EmoteID1`, `EmoteID2`, `EmoteID3`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `VerifiedBuild`) VALUES
('','I am told the farms of Westfall once supplied a bounty of crops for Stormwind. But now, the soil is barren and most of the farmers have fled.\r\n\r\nOn behalf of Darnassus I would like to offer my aid in replenishing this land. Will you assist me?',301857,0,0,0,256,0,4,0,0,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2105600,1397825600,35137211,301857,1,71037);

-- 2026_11_22_11_hotfixes_forever_nightclaw_quartermaster
INSERT IGNORE INTO `player_condition` (`ID`, `FailureDescription`, `MinLevel`, `MaxLevel`, `ClassMask`, `SkillLogic`, `LanguageID`, `MinLanguage`, `MaxLanguage`, `MaxFactionID`, `MaxReputation`, `ReputationLogic`, `CurrentPvpFaction`, `PvpMedal`, `PrevQuestLogic`, `CurrQuestLogic`, `CurrentCompletedQuestLogic`, `SpellLogic`, `ItemLogic`, `ItemFlags`, `AuraSpellLogic`, `WorldStateExpressionID`, `WeatherID`, `PartyStatus`, `LifetimeMaxPVPRank`, `AchievementLogic`, `Gender`, `NativeGender`, `AreaLogic`, `LfgLogic`, `CurrencyLogic`, `QuestKillID`, `QuestKillLogic`, `MinExpansionLevel`, `MaxExpansionLevel`, `MinAvgItemLevel`, `MaxAvgItemLevel`, `MinAvgEquippedItemLevel`, `MaxAvgEquippedItemLevel`, `PhaseUseFlags`, `PhaseID`, `PhaseGroupID`, `Flags`, `ChrSpecializationIndex`, `ChrSpecializationRole`, `ModifierTreeID`, `PowerType`, `PowerTypeComp`, `PowerTypeValue`, `MovementFlags`, `WeaponSubclassMask`, `MaxGuildLevel`, `MinGuildLevel`, `MaxExpansionTier`, `MinExpansionTier`, `MinPVPRank`, `MaxPVPRank`, `ContentTuningID`, `CovenantID`, `TraitNodeEntryLogic`, `SkillID1`, `SkillID2`, `SkillID3`, `SkillID4`, `MinSkill1`, `MinSkill2`, `MinSkill3`, `MinSkill4`, `MaxSkill1`, `MaxSkill2`, `MaxSkill3`, `MaxSkill4`, `MinFactionID1`, `MinFactionID2`, `MinFactionID3`, `MinReputation1`, `MinReputation2`, `MinReputation3`, `PrevQuestID1`, `PrevQuestID2`, `PrevQuestID3`, `PrevQuestID4`, `CurrQuestID1`, `CurrQuestID2`, `CurrQuestID3`, `CurrQuestID4`, `CurrentCompletedQuestID1`, `CurrentCompletedQuestID2`, `CurrentCompletedQuestID3`, `CurrentCompletedQuestID4`, `SpellID1`, `SpellID2`, `SpellID3`, `SpellID4`, `ItemID1`, `ItemID2`, `ItemID3`, `ItemID4`, `ItemCount1`, `ItemCount2`, `ItemCount3`, `ItemCount4`, `Explored1`, `Explored2`, `Time1`, `Time2`, `AuraSpellID1`, `AuraSpellID2`, `AuraSpellID3`, `AuraSpellID4`, `AuraStacks1`, `AuraStacks2`, `AuraStacks3`, `AuraStacks4`, `Achievement1`, `Achievement2`, `Achievement3`, `Achievement4`, `AreaID1`, `AreaID2`, `AreaID3`, `AreaID4`, `LfgStatus1`, `LfgStatus2`, `LfgStatus3`, `LfgStatus4`, `LfgCompare1`, `LfgCompare2`, `LfgCompare3`, `LfgCompare4`, `LfgValue1`, `LfgValue2`, `LfgValue3`, `LfgValue4`, `CurrencyID1`, `CurrencyID2`, `CurrencyID3`, `CurrencyID4`, `CurrencyCount1`, `CurrencyCount2`, `CurrencyCount3`, `CurrencyCount4`, `QuestKillMonster1`, `QuestKillMonster2`, `QuestKillMonster3`, `QuestKillMonster4`, `QuestKillMonster5`, `QuestKillMonster6`, `RaceMask1`, `RaceMask2`, `TraitNodeEntryID1`, `TraitNodeEntryID2`, `TraitNodeEntryID3`, `TraitNodeEntryID4`, `TraitNodeEntryMinRank1`, `TraitNodeEntryMinRank2`, `TraitNodeEntryMinRank3`, `TraitNodeEntryMinRank4`, `TraitNodeEntryMaxRank1`, `TraitNodeEntryMaxRank2`, `TraitNodeEntryMaxRank3`, `TraitNodeEntryMaxRank4`, `VerifiedBuild`) VALUES
(160975,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2758,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,70959);

-- 2026_11_22_13_hotfixes_forever_live_cache_items_1122
INSERT IGNORE INTO `item` (`ID`, `ClassID`, `SubclassID`, `Material`, `InventoryType`, `SheatheType`, `ItemPetFoodID`, `SoundOverrideSubclassID`, `IconFileDataID`, `ItemGroupSoundsID`, `ContentTuningID`, `ModifiedCraftingReagentItemID`, `Unknown1200`, `CraftingQualityID`, `ItemSquishEraID`, `RecraftReagentCountPercentage`, `OrderSource`, `VerifiedBuild`) VALUES
(11603,2,13,1,21,7,0,-1,132369,8,0,0,0,0,0,0,0,71037),
(219326,4,0,1,12,0,0,-1,236155,14,0,0,0,0,0,0,0,71037);

-- 2026_11_22_16_hotfixes_forever_live_texts_1122c
INSERT IGNORE INTO `broadcast_text` (`Text`, `Text1`, `ID`, `LanguageID`, `ConditionID`, `EmotesID`, `Flags`, `ChatBubbleDurationMs`, `VoiceOverPriorityID`, `SoundKitID1`, `SoundKitID2`, `EmoteID1`, `EmoteID2`, `EmoteID3`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `VerifiedBuild`) VALUES
('Ah, the Arcanum of Binding! I thought it would be the cornerstone of the ritual to bind--never mind. Such knowledge would melt an inferior intellect.\r\n\r\nConnecting it to Luminarian\'s works... yes, it makes sense. How did we not see it before? He did not earn the title of Magesmith merely by his arcane acumen, notable as it was; each of his masterworks involves powerful magic running through the very fibres of the metal. Truly unparalleled craftsmanship!\r\n\r\nThe power to make what never was, mine...','',324740,0,0,0,256,0,4,0,0,5,1143,1143,0,1000,1000,71037),
('Silence, mortal. You would do well to know the punishment for interrupting the ruler of this kingdom.\r\n\r\nHow fortunate--I do possess the passage containing the ritual for the blade, taken from a series of... talks... I had with Luminarian many, many eons ago. The joy of seeing the shift in their eyes as they realize who they contend with. But I digress. It reads:\r\n\r\nAs night dances on, so must day wake\r\nTo rejoin one, its pair must await\r\nSo only pure of heart may wield\r\nBlade high or perfect dark must yield\r\n\r\nIn flames born of air it must be cast\r\nOnly then will the spirit bind last\r\n\r\n-L','',324742,0,0,0,256,0,4,0,0,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2105726,1397825726,35137211,324740,1,71037),
(2105727,1397825727,35137211,324742,1,71037);

-- 2026_11_22_18_hotfixes_forever_philmor_greeting_text
INSERT IGNORE INTO `broadcast_text` (`Text`, `Text1`, `ID`, `LanguageID`, `ConditionID`, `EmotesID`, `Flags`, `ChatBubbleDurationMs`, `VoiceOverPriorityID`, `SoundKitID1`, `SoundKitID2`, `EmoteID1`, `EmoteID2`, `EmoteID3`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `VerifiedBuild`) VALUES
('Harbor work is open to everyone, but your personal safety is your own responsibility.','Harbor work is open to everyone, but your personal safety is your own responsibility.',318392,0,0,0,256,0,4,0,0,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2105950,1397825950,35137211,318392,1,71037);

-- 2026_11_24_10_hotfixes_forever_live_pushes_114311_114359
INSERT IGNORE INTO `item` (`ID`, `ClassID`, `SubclassID`, `Material`, `InventoryType`, `SheatheType`, `ItemPetFoodID`, `SoundOverrideSubclassID`, `IconFileDataID`, `ItemGroupSoundsID`, `ContentTuningID`, `ModifiedCraftingReagentItemID`, `Unknown1200`, `CraftingQualityID`, `ItemSquishEraID`, `RecraftReagentCountPercentage`, `OrderSource`, `VerifiedBuild`) VALUES
(17306,12,0,0,0,0,0,-1,134830,17,0,0,0,0,0,0,0,71037),
(17323,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17324,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17325,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17326,12,0,0,0,0,0,-1,134008,15,0,0,0,0,0,0,0,71037),
(17327,12,0,0,0,0,0,-1,134028,15,0,0,0,0,0,0,0,71037),
(17328,12,0,0,0,0,0,-1,134025,15,0,0,0,0,0,0,0,71037),
(17347,12,0,0,0,0,0,-1,133002,8,0,0,0,0,0,0,0,71037),
(17353,12,0,0,0,0,0,-1,134940,20,0,0,0,0,0,0,0,71037),
(17354,12,0,0,0,0,0,-1,136206,8,0,0,0,0,0,0,0,71037),
(17362,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17363,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17411,12,0,0,0,0,0,-1,134064,9,0,0,0,0,0,0,0,71037),
(17422,12,0,0,0,0,0,-1,135050,9,0,0,0,0,0,0,0,71037),
(17423,12,0,0,0,0,0,-1,134125,24,0,0,0,0,0,0,0,71037),
(17442,12,0,0,0,0,0,-1,134940,20,0,0,0,0,0,0,0,71037),
(17502,12,0,0,0,0,0,-1,133439,8,0,0,0,0,0,0,0,71037),
(17503,12,0,0,0,0,0,-1,133437,8,0,0,0,0,0,0,0,71037),
(17504,12,0,0,0,0,0,-1,133445,8,0,0,0,0,0,0,0,71037),
(17505,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17506,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17507,12,0,0,0,0,0,-1,135148,12,0,0,0,0,0,0,0,71037),
(17522,12,0,0,0,0,0,-1,132761,13,0,0,0,0,0,0,0,71037),
(17542,12,0,0,0,0,0,-1,132762,13,0,0,0,0,0,0,0,71037),
(17642,12,0,0,0,0,0,-1,134354,15,0,0,0,0,0,0,0,71037),
(17643,12,0,0,0,0,0,-1,134354,15,0,0,0,0,0,0,0,71037),
(17822,12,0,0,0,0,0,-1,134269,20,0,0,0,0,0,0,0,71037),
(17823,12,0,0,0,0,0,-1,134332,20,0,0,0,0,0,0,0,71037),
(17849,12,0,0,0,0,0,-1,132483,7,0,0,0,0,0,0,0,71037),
(17850,12,0,0,0,0,0,-1,132484,7,0,0,0,0,0,0,0,71037),
(18148,12,0,0,0,0,0,-1,133731,12,0,0,0,0,0,0,0,71037),
(272432,4,9,2,28,0,0,-1,1020304,12,0,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `item_sparse` (`ID`, `Description`, `Display3`, `Display2`, `Display1`, `Display`, `ExpansionID`, `DmgVariance`, `LimitCategory`, `DurationInInventory`, `QualityModifier`, `BagFamily`, `StartQuestID`, `LanguageID`, `ItemRange`, `StatPercentageOfSocket1`, `StatPercentageOfSocket2`, `StatPercentageOfSocket3`, `StatPercentageOfSocket4`, `StatPercentageOfSocket5`, `StatPercentageOfSocket6`, `StatPercentageOfSocket7`, `StatPercentageOfSocket8`, `StatPercentageOfSocket9`, `StatPercentageOfSocket10`, `StatPercentEditor1`, `StatPercentEditor2`, `StatPercentEditor3`, `StatPercentEditor4`, `StatPercentEditor5`, `StatPercentEditor6`, `StatPercentEditor7`, `StatPercentEditor8`, `StatPercentEditor9`, `StatPercentEditor10`, `StatModifierBonusStat1`, `StatModifierBonusStat2`, `StatModifierBonusStat3`, `StatModifierBonusStat4`, `StatModifierBonusStat5`, `StatModifierBonusStat6`, `StatModifierBonusStat7`, `StatModifierBonusStat8`, `StatModifierBonusStat9`, `StatModifierBonusStat10`, `Stackable`, `MaxCount`, `MinReputation`, `RequiredAbility`, `AllowableRace1`, `AllowableRace2`, `SellPrice`, `BuyPrice`, `VendorStackCount`, `PriceVariance`, `PriceRandomValue`, `Flags1`, `Flags2`, `Flags3`, `Flags4`, `Flags5`, `FactionRelated`, `ModifiedCraftingReagentItemID`, `ContentTuningID`, `PlayerLevelToItemLevelCurveID`, `ItemLevelOffsetCurveID`, `ItemLevelOffsetItemLevel`, `ItemSquishEraID`, `ItemNameDescriptionID`, `RequiredTransmogHoliday`, `RequiredHoliday`, `GemProperties`, `SocketMatchEnchantmentId`, `TotemCategoryID`, `InstanceBound`, `ZoneBound1`, `ZoneBound2`, `ItemSet`, `LockID`, `PageID`, `ItemDelay`, `MinFactionID`, `RequiredSkillRank`, `RequiredSkill`, `ItemLevel`, `AllowableClass`, `ArtifactID`, `SpellWeight`, `SpellWeightCategory`, `SocketType1`, `SocketType2`, `SocketType3`, `SheatheType`, `Material`, `PageMaterialID`, `Bonding`, `DamageDamageType`, `ContainerSlots`, `RequiredPVPMedal`, `RequiredPVPRank`, `RequiredLevel`, `InventoryType`, `OverallQualityID`, `AmmunitionType`, `VerifiedBuild`) VALUES
(17306,'','','','','Stormpike Soldier\'s Blood',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17323,'','','','','Mulverick\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17324,'','','','','Guse\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17325,'','','','','Jeztor\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17326,'Alliance: the other, other, OTHER, white meat.','','','','Stormpike Soldier\'s Flesh',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17327,'','','','','Stormpike Lieutenant\'s Flesh',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17328,'','','','','Stormpike Commander\'s Flesh',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17347,'','','','','Syndicate Man Tracker (MURP)',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,71037),
(17353,'','','','','Stormpike Assault Orders',0,0,0,900,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17354,'','','','','Master Ryson\'s All Seeing Eye',0,0,0,900,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17362,'','','','','Ryson\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17363,'','','','','Ryson\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17411,'','','','','Steamsaw',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17422,'Return to your base blacksmith to help upgrade troops','','','','Armor Scraps',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,2,10,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17423,'','','','','Storm Crystal',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17442,'Give to Warmaster Garrick in the Field of Strife','','','','Frostwolf Assault Orders',0,0,0,900,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17502,'','','','','Frostwolf Soldier\'s Medal',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17503,'','','','','Frostwolf Lieutenant\'s Medal',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17504,'','','','','Frostwolf Commander\'s Medal',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17505,'','','','','Ichman\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17506,'','','','','Vipore\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17507,'','','','','Slidore\'s Beacon',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,64,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17522,'','','','','Irondeep Supplies',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,20,0,0,0,-1,-1,2,8,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17542,'','','','','Coldtooth Supplies',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,20,0,0,0,-1,-1,2,8,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17642,'','','','','Alterac Ram Hide',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17643,'','','','','Frostwolf Hide',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,100,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2597,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,71037),
(17822,'','','','','Frostwolf Maps',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17823,'','','','','Stormpike Battle Plans',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,0,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17849,'','','','','Stormpike Banner',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(17850,'','','','','Frostwolf Banner',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,0,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,71037),
(18148,'','','','','Skull of Korrak',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,0,0,-1,-1,0,0,1,1,1,2048,24580,2048,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,60,-1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,1,0,1,0,71037);
INSERT IGNORE INTO `quest_v2` (`ID`, `UniqueBitFlag`, `UiQuestDetailsTheme`, `VerifiedBuild`) VALUES
(98216,71417,0,71037),
(98310,71507,0,71037),
(98313,71510,0,71037);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2105953,1397825953,1344507586,17306,1,71037),
(2105954,1397825954,1344507586,17323,1,71037),
(2105955,1397825955,1344507586,17324,1,71037),
(2105956,1397825956,1344507586,17325,1,71037),
(2105957,1397825957,1344507586,17326,1,71037),
(2105958,1397825958,1344507586,17327,1,71037),
(2105959,1397825959,1344507586,17328,1,71037),
(2105960,1397825960,1344507586,17347,1,71037),
(2105961,1397825961,1344507586,17353,1,71037),
(2105962,1397825962,1344507586,17354,1,71037),
(2105963,1397825963,1344507586,17362,1,71037),
(2105964,1397825964,1344507586,17363,1,71037),
(2105965,1397825965,1344507586,17411,1,71037),
(2105966,1397825966,1344507586,17422,1,71037),
(2105967,1397825967,1344507586,17423,1,71037),
(2105968,1397825968,1344507586,17442,1,71037),
(2105969,1397825969,1344507586,17502,1,71037),
(2105970,1397825970,1344507586,17503,1,71037),
(2105971,1397825971,1344507586,17504,1,71037),
(2105972,1397825972,1344507586,17505,1,71037),
(2105973,1397825973,1344507586,17506,1,71037),
(2105974,1397825974,1344507586,17507,1,71037),
(2105975,1397825975,1344507586,17522,1,71037),
(2105976,1397825976,1344507586,17542,1,71037),
(2105977,1397825977,1344507586,17642,1,71037),
(2105978,1397825978,1344507586,17643,1,71037),
(2105979,1397825979,1344507586,17822,1,71037),
(2105980,1397825980,1344507586,17823,1,71037),
(2105981,1397825981,1344507586,17849,1,71037),
(2105982,1397825982,1344507586,17850,1,71037),
(2105983,1397825983,1344507586,18148,1,71037),
(2106027,1397826027,2442913102,17306,1,71037),
(2106028,1397826028,2442913102,17323,1,71037),
(2106029,1397826029,2442913102,17324,1,71037),
(2106030,1397826030,2442913102,17325,1,71037),
(2106031,1397826031,2442913102,17326,1,71037),
(2106032,1397826032,2442913102,17327,1,71037),
(2106033,1397826033,2442913102,17328,1,71037),
(2106034,1397826034,2442913102,17347,1,71037),
(2106035,1397826035,2442913102,17353,1,71037),
(2106036,1397826036,2442913102,17354,1,71037),
(2106037,1397826037,2442913102,17362,1,71037),
(2106038,1397826038,2442913102,17363,1,71037),
(2106039,1397826039,2442913102,17411,1,71037),
(2106040,1397826040,2442913102,17422,1,71037),
(2106041,1397826041,2442913102,17423,1,71037),
(2106042,1397826042,2442913102,17442,1,71037),
(2106043,1397826043,2442913102,17502,1,71037),
(2106044,1397826044,2442913102,17503,1,71037),
(2106045,1397826045,2442913102,17504,1,71037),
(2106046,1397826046,2442913102,17505,1,71037),
(2106047,1397826047,2442913102,17506,1,71037),
(2106048,1397826048,2442913102,17507,1,71037),
(2106049,1397826049,2442913102,17522,1,71037),
(2106050,1397826050,2442913102,17542,1,71037),
(2106051,1397826051,2442913102,17642,1,71037),
(2106052,1397826052,2442913102,17643,1,71037),
(2106053,1397826053,2442913102,17822,1,71037),
(2106054,1397826054,2442913102,17823,1,71037),
(2106055,1397826055,2442913102,17849,1,71037),
(2106056,1397826056,2442913102,17850,1,71037),
(2106057,1397826057,2442913102,18148,1,71037),
(2106101,1397826101,986198281,98216,1,71037),
(2106102,1397826102,986198281,98310,1,71037),
(2106103,1397826103,986198281,98313,1,71037),
(2106108,1397826108,3037505077,17323,1,71037),
(2106109,1397826109,3037505077,17324,1,71037),
(2106110,1397826110,3037505077,17325,1,71037),
(2106115,1397826115,3037505077,17353,1,71037),
(2106117,1397826117,3037505077,17362,1,71037),
(2106118,1397826118,3037505077,17363,1,71037),
(2106122,1397826122,3037505077,17442,1,71037),
(2106126,1397826126,3037505077,17505,1,71037),
(2106127,1397826127,3037505077,17506,1,71037),
(2106128,1397826128,3037505077,17507,1,71037);

-- 2026_11_24_11_hotfixes_forever_live_pushes_114199_114366
INSERT IGNORE INTO `spell_effect` (`ID`, `EffectAura`, `DifficultyID`, `EffectIndex`, `Effect`, `EffectAmplitude`, `EffectAttributes`, `EffectAuraPeriod`, `EffectBonusCoefficient`, `EffectChainAmplitude`, `EffectChainTargets`, `EffectItemType`, `EffectMechanic`, `EffectPointsPerResource`, `EffectPosFacing`, `EffectRealPointsPerLevel`, `EffectTriggerSpell`, `BonusCoefficientFromAP`, `PvpMultiplier`, `Coefficient`, `Variance`, `ResourceCoefficient`, `GroupSizeBasePointsCoefficient`, `EffectBasePoints`, `ScalingClass`, `TargetNodeGraph`, `EffectMiscValue1`, `EffectMiscValue2`, `EffectRadiusIndex1`, `EffectRadiusIndex2`, `EffectSpellClassMask1`, `EffectSpellClassMask2`, `EffectSpellClassMask3`, `EffectSpellClassMask4`, `ImplicitTarget1`, `ImplicitTarget2`, `SpellID`, `VerifiedBuild`) VALUES
(1214709,338,0,0,6,0,0,0,1,1,0,0,0,0,0,0,0,0,1,0,0,0,1,20,0,0,0,0,0,0,0,0,0,0,1,0,1225497,71037),
(1323031,9,0,2,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,-1,0,0,0,0,10,10,0,0,0,0,16,16,1299048,71037);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2106238,1397826238,4030871717,1214709,1,71037),
(2106239,1397826239,4030871717,1323031,1,71037);

-- 2026_11_24_12_hotfixes_forever_live_late_records_113071_114101
INSERT IGNORE INTO `creature_display_info` (`ID`, `ModelID`, `SoundID`, `SizeClass`, `CreatureModelScale`, `CreatureModelAlpha`, `BloodID`, `ExtendedDisplayInfoID`, `NPCSoundID`, `ParticleColorID`, `PortraitCreatureDisplayInfoID`, `PortraitTextureFileDataID`, `ObjectEffectPackageID`, `AnimReplacementSetID`, `Flags`, `StateSpellVisualKitID`, `PlayerOverrideScale`, `PetInstanceScale`, `UnarmedWeaponType`, `MountPoofSpellVisualKitID`, `DissolveEffectID`, `Gender`, `DissolveOutEffectID`, `CreatureModelMinLod`, `ConditionalCreatureModelID`, `Unknown_1100_1`, `Unknown_1100_2`, `TextureVariationFileDataID1`, `TextureVariationFileDataID2`, `TextureVariationFileDataID3`, `TextureVariationFileDataID4`, `VerifiedBuild`) VALUES
(139975,18535,0,0,1,255,0,0,0,0,0,0,0,0,0,0,0,0.7,-1,0,0,2,0,0,0,45,0,0,0,0,0,71037);
INSERT IGNORE INTO `creature_model_data` (`ID`, `GeoBox1`, `GeoBox2`, `GeoBox3`, `GeoBox4`, `GeoBox5`, `GeoBox6`, `Flags`, `FileDataID`, `WalkSpeed`, `RunSpeed`, `BloodID`, `FootprintTextureID`, `FootprintTextureLength`, `FootprintTextureWidth`, `FootprintParticleScale`, `FoleyMaterialID`, `FootstepCameraEffectID`, `DeathThudCameraEffectID`, `SoundID`, `SizeClass`, `CollisionWidth`, `CollisionHeight`, `WorldEffectScale`, `CreatureGeosetDataID`, `HoverHeight`, `AttachedEffectScale`, `ModelScale`, `MissileCollisionRadius`, `MissileCollisionPush`, `MissileCollisionRaise`, `MountHeight`, `OverrideLootEffectScale`, `OverrideNameScale`, `OverrideSelectionRadius`, `TamedPetBaseScale`, `MountScaleOtherIndex`, `MountScaleSelf`, `Unknown1100`, `MountScaleOther1`, `MountScaleOther2`, `VerifiedBuild`) VALUES
(18535,-1.17991,-1.38433,-4.13512,1.55643,1.12589,1.34252,0,166042,0,0,1,0,18,12,1,0,0,0,0,0,-20000000,-20000000,1,0,0,1,0.1,0,0,0,0,0,0,0,1,0,1,0,1,1,71037);
INSERT IGNORE INTO `item_currency_cost` (`ID`, `ItemID`, `VerifiedBuild`) VALUES
(113581,285289,71037),
(113582,285289,71037),
(113583,285289,71037),
(113584,285289,71037),
(113585,285289,71037),
(113586,285290,71037),
(113587,285290,71037),
(113588,285290,71037),
(113589,285290,71037),
(113590,285290,71037),
(113591,285291,71037),
(113592,285291,71037),
(113593,285291,71037),
(113594,285291,71037),
(113595,285291,71037),
(115042,289559,71037),
(115043,289560,71037),
(115044,289560,71037),
(115045,289560,71037),
(115046,289560,71037),
(115047,289560,71037);
INSERT IGNORE INTO `item_effect` (`ID`, `LegacySlotIndex`, `TriggerType`, `Charges`, `CoolDownMSec`, `CategoryCoolDownMSec`, `SpellCategoryID`, `SpellID`, `ChrSpecializationID`, `PlayerConditionID`, `VerifiedBuild`) VALUES
(236131,0,0,0,300000,-1,0,1307014,0,0,71037),
(236454,1,0,0,180000,10000,2554,17330,0,0,71037),
(237429,0,1,0,-1,-1,0,1330916,0,0,71037);
INSERT IGNORE INTO `item_set_spell` (`ID`, `ChrSpecID`, `SpellID`, `TraitSubTreeID`, `Threshold`, `ItemSetID`, `VerifiedBuild`) VALUES
(8290,0,1330858,0,3,2130,71037);
INSERT IGNORE INTO `location` (`ID`, `PosX`, `PosY`, `PosZ`, `Rot1`, `Rot2`, `Rot3`, `VerifiedBuild`) VALUES
(556778,801.753,605.223,-53.975,0,0,133.317,71037),
(556779,745.605,664.77,-53.975,0,0,97.297,71037),
(556780,787.482,716.669,-53.975,0,0,30.4361,71037),
(556781,865.138,735.001,-53.975,0,0,10.1711,71037),
(556782,916.786,739.867,-53.975,0,0,50.5696,71037),
(556783,910.894,790.646,-53.975,0,0,95.4822,71037),
(556784,910.938,800.802,-53.975,0,0,89.75,71037);
INSERT IGNORE INTO `player_condition` (`ID`, `FailureDescription`, `MinLevel`, `MaxLevel`, `ClassMask`, `SkillLogic`, `LanguageID`, `MinLanguage`, `MaxLanguage`, `MaxFactionID`, `MaxReputation`, `ReputationLogic`, `CurrentPvpFaction`, `PvpMedal`, `PrevQuestLogic`, `CurrQuestLogic`, `CurrentCompletedQuestLogic`, `SpellLogic`, `ItemLogic`, `ItemFlags`, `AuraSpellLogic`, `WorldStateExpressionID`, `WeatherID`, `PartyStatus`, `LifetimeMaxPVPRank`, `AchievementLogic`, `Gender`, `NativeGender`, `AreaLogic`, `LfgLogic`, `CurrencyLogic`, `QuestKillID`, `QuestKillLogic`, `MinExpansionLevel`, `MaxExpansionLevel`, `MinAvgItemLevel`, `MaxAvgItemLevel`, `MinAvgEquippedItemLevel`, `MaxAvgEquippedItemLevel`, `PhaseUseFlags`, `PhaseID`, `PhaseGroupID`, `Flags`, `ChrSpecializationIndex`, `ChrSpecializationRole`, `ModifierTreeID`, `PowerType`, `PowerTypeComp`, `PowerTypeValue`, `MovementFlags`, `WeaponSubclassMask`, `MaxGuildLevel`, `MinGuildLevel`, `MaxExpansionTier`, `MinExpansionTier`, `MinPVPRank`, `MaxPVPRank`, `ContentTuningID`, `CovenantID`, `TraitNodeEntryLogic`, `SkillID1`, `SkillID2`, `SkillID3`, `SkillID4`, `MinSkill1`, `MinSkill2`, `MinSkill3`, `MinSkill4`, `MaxSkill1`, `MaxSkill2`, `MaxSkill3`, `MaxSkill4`, `MinFactionID1`, `MinFactionID2`, `MinFactionID3`, `MinReputation1`, `MinReputation2`, `MinReputation3`, `PrevQuestID1`, `PrevQuestID2`, `PrevQuestID3`, `PrevQuestID4`, `CurrQuestID1`, `CurrQuestID2`, `CurrQuestID3`, `CurrQuestID4`, `CurrentCompletedQuestID1`, `CurrentCompletedQuestID2`, `CurrentCompletedQuestID3`, `CurrentCompletedQuestID4`, `SpellID1`, `SpellID2`, `SpellID3`, `SpellID4`, `ItemID1`, `ItemID2`, `ItemID3`, `ItemID4`, `ItemCount1`, `ItemCount2`, `ItemCount3`, `ItemCount4`, `Explored1`, `Explored2`, `Time1`, `Time2`, `AuraSpellID1`, `AuraSpellID2`, `AuraSpellID3`, `AuraSpellID4`, `AuraStacks1`, `AuraStacks2`, `AuraStacks3`, `AuraStacks4`, `Achievement1`, `Achievement2`, `Achievement3`, `Achievement4`, `AreaID1`, `AreaID2`, `AreaID3`, `AreaID4`, `LfgStatus1`, `LfgStatus2`, `LfgStatus3`, `LfgStatus4`, `LfgCompare1`, `LfgCompare2`, `LfgCompare3`, `LfgCompare4`, `LfgValue1`, `LfgValue2`, `LfgValue3`, `LfgValue4`, `CurrencyID1`, `CurrencyID2`, `CurrencyID3`, `CurrencyID4`, `CurrencyCount1`, `CurrencyCount2`, `CurrencyCount3`, `CurrencyCount4`, `QuestKillMonster1`, `QuestKillMonster2`, `QuestKillMonster3`, `QuestKillMonster4`, `QuestKillMonster5`, `QuestKillMonster6`, `RaceMask1`, `RaceMask2`, `TraitNodeEntryID1`, `TraitNodeEntryID2`, `TraitNodeEntryID3`, `TraitNodeEntryID4`, `TraitNodeEntryMinRank1`, `TraitNodeEntryMinRank2`, `TraitNodeEntryMinRank3`, `TraitNodeEntryMinRank4`, `TraitNodeEntryMaxRank1`, `TraitNodeEntryMaxRank2`, `TraitNodeEntryMaxRank3`, `TraitNodeEntryMaxRank4`, `VerifiedBuild`) VALUES
(5774,'',0,0,0,0,0,0,0,0,0,0,0,0,65537,0,0,0,0,0,0,3741,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6403,4322,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(164834,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,603,980,1225228,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(166138,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,21084,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(166505,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,983061,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,471762,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,768,5487,783,9634,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167366,'',0,0,1104,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167884,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,54751,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167916,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,65536,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1328664,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167917,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,65536,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1328666,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167918,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,65536,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1328668,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167920,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,65536,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1328669,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167921,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,65536,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1328670,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(167922,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,65536,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1328671,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(168025,'',0,0,0,0,0,0,0,0,0,0,0,0,65536,65536,65536,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,484280,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,93521,0,0,0,93521,0,0,0,93521,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(168116,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,484603,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(168181,'',0,0,0,0,0,0,0,0,0,0,0,0,65536,65536,65536,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,484280,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,93521,0,0,0,93521,0,0,0,93521,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037),
(168226,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,1,-1,-1,0,-1,0,0,0,0,0,0,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1311034,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `spell_aura_options` (`ID`, `DifficultyID`, `CumulativeAura`, `ProcCategoryRecovery`, `ProcChance`, `ProcCharges`, `SpellProcsPerMinuteID`, `ProcTypeMask1`, `ProcTypeMask2`, `SpellID`, `VerifiedBuild`) VALUES
(132982,0,0,0,3,0,0,81920,0,23688,71037),
(133834,0,0,0,2,0,0,0,0,23684,71037),
(249243,0,0,45000,15,0,0,4,32,1330858,71037),
(249245,0,0,20000,10,0,0,69972,0,1330916,71037),
(249276,0,0,0,100,2,0,139936,0,1331324,71037);
INSERT IGNORE INTO `spell_categories` (`ID`, `DifficultyID`, `Category`, `DefenseType`, `DiminishType`, `DispelType`, `Mechanic`, `PreventionType`, `StartRecoveryCategory`, `ChargeCategory`, `SpellID`, `VerifiedBuild`) VALUES
(191255,0,0,1,0,0,0,0,0,0,1330858,71037),
(191269,0,0,1,0,1,0,0,0,0,1330916,71037),
(191331,0,0,3,0,0,0,2,0,0,1331318,71037),
(191334,0,0,1,0,1,0,1,0,0,1331324,71037),
(191416,0,38,0,0,0,0,0,0,0,1331727,71037);
INSERT IGNORE INTO `spell_effect` (`ID`, `EffectAura`, `DifficultyID`, `EffectIndex`, `Effect`, `EffectAmplitude`, `EffectAttributes`, `EffectAuraPeriod`, `EffectBonusCoefficient`, `EffectChainAmplitude`, `EffectChainTargets`, `EffectItemType`, `EffectMechanic`, `EffectPointsPerResource`, `EffectPosFacing`, `EffectRealPointsPerLevel`, `EffectTriggerSpell`, `BonusCoefficientFromAP`, `PvpMultiplier`, `Coefficient`, `Variance`, `ResourceCoefficient`, `GroupSizeBasePointsCoefficient`, `EffectBasePoints`, `ScalingClass`, `TargetNodeGraph`, `EffectMiscValue1`, `EffectMiscValue2`, `EffectRadiusIndex1`, `EffectRadiusIndex2`, `EffectSpellClassMask1`, `EffectSpellClassMask2`, `EffectSpellClassMask3`, `EffectSpellClassMask4`, `ImplicitTarget1`, `ImplicitTarget2`, `SpellID`, `VerifiedBuild`) VALUES
(701084,0,0,0,10,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0.4,0,1,198,0,0,0,0,0,0,0,0,0,0,1,0,23682,71037),
(1114590,0,0,0,179,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,3,0,0,30821,0,0,0,0,0,0,0,87,0,429961,71037),
(1114591,0,0,1,28,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,1,0,0,214589,61,0,0,0,0,0,0,87,0,429961,71037),
(1371201,42,0,0,6,0,0,0,0,1,0,0,0,0,0,0,1315077,0,1,0,0,0,1,140,0,0,0,0,0,0,0,0,0,0,1,0,1330858,71037),
(1371274,4,0,0,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1330904,71037),
(1371297,42,0,0,6,0,0,0,0,1,0,0,0,0,0,0,1315767,0,1,0,0,0,1,-60,0,0,0,0,0,0,0,0,0,0,1,0,1330916,71037),
(1371298,124,0,1,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,-60,0,0,0,0,0,0,0,0,0,0,6,0,1330916,71037),
(1371774,0,0,0,2,0,0,0,1,1,0,0,0,0,0,0,0,0,1,0,0.2,0,1,15,0,0,0,0,0,13,0,0,0,0,22,15,1331318,71037),
(1371784,14,0,0,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,50,0,0,4,0,0,0,0,0,0,0,6,0,1331324,71037),
(1372164,4,0,1,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,2,0,0,0,0,0,0,0,0,0,0,1,0,23686,71037),
(1372287,4,0,0,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1331671,71037),
(1372440,30,0,0,6,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,60,0,0,356,0,0,0,0,0,0,0,1,0,1331727,71037);
INSERT IGNORE INTO `spell_interrupts` (`ID`, `DifficultyID`, `InterruptFlags`, `AuraInterruptFlags1`, `AuraInterruptFlags2`, `ChannelInterruptFlags1`, `ChannelInterruptFlags2`, `SpellID`, `VerifiedBuild`) VALUES
(205012,0,1563,268566538,0,0,0,429960,71037),
(252836,0,15,0,0,0,0,1331324,71037);
INSERT IGNORE INTO `spell_item_enchantment` (`ID`, `Name`, `HordeName`, `Duration`, `EffectArg1`, `EffectArg2`, `EffectArg3`, `Flags`, `EffectScalingPoints1`, `EffectScalingPoints2`, `EffectScalingPoints3`, `IconFileDataID`, `MinItemLevel`, `MaxItemLevel`, `TransmogUseConditionID`, `TransmogCost`, `Field_12_1_5_69594_021`, `EffectPointsMin1`, `EffectPointsMin2`, `EffectPointsMin3`, `ItemVisual`, `RequiredSkillID`, `RequiredSkillRank`, `ItemLevel`, `Charges`, `Effect1`, `Effect2`, `Effect3`, `ScalingClass`, `ScalingClassRestricted`, `ConditionID`, `MinLevel`, `MaxLevel`, `VerifiedBuild`) VALUES
(8773,'Fishing Lure +$k1','',300,1331727,1277246,0,0,0,0,0,134895,0,0,0,0,0,60,0,0,0,0,0,1,0,3,3,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `spell_levels` (`ID`, `DifficultyID`, `MaxLevel`, `MaxPassiveAuraLevel`, `BaseLevel`, `SpellLevel`, `SpellID`, `VerifiedBuild`) VALUES
(154395,0,0,0,0,0,1330858,71037),
(154396,0,0,0,0,1,1330916,71037),
(154410,0,0,0,0,62,1331318,71037),
(154411,0,0,0,0,50,1331324,71037);
INSERT IGNORE INTO `spell_misc` (`ID`, `Attributes1`, `Attributes2`, `Attributes3`, `Attributes4`, `Attributes5`, `Attributes6`, `Attributes7`, `Attributes8`, `Attributes9`, `Attributes10`, `Attributes11`, `Attributes12`, `Attributes13`, `Attributes14`, `Attributes15`, `Attributes16`, `Attributes17`, `DifficultyID`, `CastingTimeIndex`, `DurationIndex`, `PvPDurationIndex`, `RangeIndex`, `SchoolMask`, `Speed`, `LaunchDelay`, `MinDuration`, `SpellIconFileDataID`, `ActiveIconFileDataID`, `ContentTuningID`, `ShowFutureSpellPlayerConditionID`, `SpellVisualScript`, `ActiveSpellVisualScript`, `SpellID`, `VerifiedBuild`) VALUES
(331615,192,268435456,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,0,0,1,8,0,0,0,135934,0,0,0,0,0,23686,71037),
(331977,192,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,0,0,1,2,0,0,0,135953,0,0,0,0,0,23689,71037),
(722114,268435840,256,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,21,0,1,1,0,0,0,133662,0,0,0,0,0,429960,71037),
(722115,268435472,0,0,0,0,0,0,0,268435456,0,0,0,0,0,0,8192,0,0,653,40,0,96,1,0,0,0,133662,0,0,0,0,0,429961,71037),
(853696,262144,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,1,0,1,1,0,0,0,132848,0,0,0,0,0,1307014,71037),
(861311,159383872,32,540673,1048576,0,393224,4096,0,32,2048,4194304,67108864,0,2,16,8192,0,0,1,0,0,1,1,0,0,0,132501,0,0,0,0,0,1315080,71037),
(876017,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,0,0,135,32,0,0,0,136136,0,0,0,0,0,1330858,71037),
(876059,256,268435456,0,0,1,0,1024,0,0,0,0,0,0,0,0,0,0,0,1,21,0,1,1,0,0,0,136243,0,0,0,0,0,1330904,71037),
(876071,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,0,0,6,1,0,0,0,132121,0,0,0,0,0,1330916,71037),
(876355,16,136,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,1,0,0,0,132318,0,0,0,0,0,1331318,71037),
(876361,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,4,4,0,4,4,0,0,0,135807,0,0,0,0,0,1331324,71037),
(876692,-2147483392,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,21,0,1,1,0,0,0,133662,0,0,0,0,0,1331671,71037),
(876732,192,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,0,0,1,1,0,0,0,136245,0,0,0,0,0,1331727,71037);
INSERT IGNORE INTO `spell_name` (`ID`, `Name`, `VerifiedBuild`) VALUES
(1330858,'Lash of the Dark Rider',71037),
(1330904,'[DNT] Scarlet Tracking',71037),
(1330916,'Howler\'s Cry',71037),
(1331318,'Smash',71037),
(1331324,'Mark of Flames',71037),
(1331671,'Resting',71037),
(1331727,'Fishing Skill +60',71037);
INSERT IGNORE INTO `spell_target_restrictions` (`ID`, `DifficultyID`, `ConeDegrees`, `MaxTargets`, `MaxTargetLevel`, `TargetCreatureType`, `Targets`, `Width`, `SpellID`, `VerifiedBuild`) VALUES
(358799,0,0,0,0,0,64,0,429961,71037);
INSERT IGNORE INTO `spell_visual_effect_name` (`ID`, `ModelFileDataID`, `BaseMissileSpeed`, `Scale`, `MinAllowedScale`, `MaxAllowedScale`, `Alpha`, `Flags`, `TextureFileDataID`, `EffectRadius`, `Type`, `GenericID`, `RibbonQualityID`, `DissolveEffectID`, `ModelPosition`, `Unknown901`, `Unknown1100`, `VerifiedBuild`) VALUES
(58561,877042,0,1,0.5,1.5,1,0,0,0,0,0,0,0,-1,0,0,71037),
(58562,897414,0,1,0.5,1.5,1,0,0,0,0,0,0,0,-1,0,0,71037);
INSERT IGNORE INTO `spell_visual_kit` (`ID`, `ClutterLevel`, `FallbackSpellVisualKitId`, `DelayMin`, `DelayMax`, `MinimumSpellVisualDensityFilterType`, `MinimumSpellVisualDensityFilterParam`, `ReducedSpellVisualDensityFilterType`, `ReducedSpellVisualDensityFilterParam`, `Flags1`, `Flags2`, `VerifiedBuild`) VALUES
(288500,0,0,0,0,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `spell_x_spell_visual` (`ID`, `DifficultyID`, `SpellVisualID`, `Probability`, `Flags`, `Priority`, `SpellIconFileID`, `ActiveIconFileID`, `ViewerUnitConditionID`, `ViewerPlayerConditionID`, `CasterUnitConditionID`, `CasterPlayerConditionID`, `SpellID`, `VerifiedBuild`) VALUES
(541664,0,792,1,0,1,0,0,0,0,0,0,1330858,71037),
(541693,0,210,1,0,1,0,0,0,0,0,0,1330916,71037),
(541865,0,5559,1,0,1,0,0,0,0,0,0,1331318,71037),
(541869,0,3479,1,0,1,0,0,0,0,0,0,1331324,71037);
INSERT IGNORE INTO `unit_condition` (`ID`, `Flags`, `Variable1`, `Variable2`, `Variable3`, `Variable4`, `Variable5`, `Variable6`, `Variable7`, `Variable8`, `Op1`, `Op2`, `Op3`, `Op4`, `Op5`, `Op6`, `Op7`, `Op8`, `Value1`, `Value2`, `Value3`, `Value4`, `Value5`, `Value6`, `Value7`, `Value8`, `VerifiedBuild`) VALUES
(7486,0,31,32,85,0,0,0,0,0,2,2,2,0,0,0,0,0,1,1,1,0,0,0,0,0,71037),
(10177,0,31,85,0,0,0,0,0,0,2,2,0,0,0,0,0,0,1,1,0,0,0,0,0,0,71037);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2106329,1397826329,3218799089,139975,1,71037),
(2106330,1397826330,2137612197,18535,1,71037),
(2106332,1397826332,1876974313,113581,1,71037),
(2106333,1397826333,1876974313,113582,1,71037),
(2106334,1397826334,1876974313,113583,1,71037),
(2106335,1397826335,1876974313,113584,1,71037),
(2106336,1397826336,1876974313,113585,1,71037),
(2106337,1397826337,1876974313,113586,1,71037),
(2106338,1397826338,1876974313,113587,1,71037),
(2106339,1397826339,1876974313,113588,1,71037),
(2106340,1397826340,1876974313,113589,1,71037),
(2106341,1397826341,1876974313,113590,1,71037),
(2106342,1397826342,1876974313,113591,1,71037),
(2106343,1397826343,1876974313,113592,1,71037),
(2106344,1397826344,1876974313,113593,1,71037),
(2106345,1397826345,1876974313,113594,1,71037),
(2106346,1397826346,1876974313,113595,1,71037),
(2106347,1397826347,1876974313,115042,1,71037),
(2106348,1397826348,1876974313,115043,1,71037),
(2106349,1397826349,1876974313,115044,1,71037),
(2106350,1397826350,1876974313,115045,1,71037),
(2106351,1397826351,1876974313,115046,1,71037),
(2106352,1397826352,1876974313,115047,1,71037),
(2106353,1397826353,1073915313,236131,1,71037),
(2106354,1397826354,1073915313,236454,1,71037),
(2106355,1397826355,1073915313,237429,1,71037),
(2106357,1397826357,2252716921,8290,1,71037),
(2106360,1397826360,961296167,556778,1,71037),
(2106361,1397826361,961296167,556779,1,71037),
(2106362,1397826362,961296167,556780,1,71037),
(2106363,1397826363,961296167,556781,1,71037),
(2106364,1397826364,961296167,556782,1,71037),
(2106365,1397826365,961296167,556783,1,71037),
(2106366,1397826366,961296167,556784,1,71037),
(2106367,1397826367,3108775943,5774,1,71037),
(2106368,1397826368,3108775943,164834,1,71037),
(2106369,1397826369,3108775943,166138,1,71037),
(2106370,1397826370,3108775943,166505,1,71037),
(2106371,1397826371,3108775943,167366,1,71037),
(2106372,1397826372,3108775943,167884,1,71037),
(2106373,1397826373,3108775943,167916,1,71037),
(2106374,1397826374,3108775943,167917,1,71037),
(2106375,1397826375,3108775943,167918,1,71037),
(2106376,1397826376,3108775943,167920,1,71037),
(2106377,1397826377,3108775943,167921,1,71037),
(2106378,1397826378,3108775943,167922,1,71037),
(2106379,1397826379,3108775943,168025,1,71037),
(2106380,1397826380,3108775943,168116,1,71037),
(2106381,1397826381,3108775943,168181,1,71037),
(2106382,1397826382,3108775943,168226,1,71037),
(2106383,1397826383,4096770149,132982,1,71037),
(2106384,1397826384,4096770149,133834,1,71037),
(2106385,1397826385,4096770149,249243,1,71037),
(2106386,1397826386,4096770149,249245,1,71037),
(2106387,1397826387,4096770149,249276,1,71037),
(2106388,1397826388,3689412649,191255,1,71037),
(2106389,1397826389,3689412649,191269,1,71037),
(2106390,1397826390,3689412649,191331,1,71037),
(2106391,1397826391,3689412649,191334,1,71037),
(2106392,1397826392,3689412649,191416,1,71037),
(2106393,1397826393,4030871717,701084,1,71037),
(2106394,1397826394,4030871717,1114590,1,71037),
(2106395,1397826395,4030871717,1114591,1,71037),
(2106400,1397826400,4030871717,1371201,1,71037),
(2106401,1397826401,4030871717,1371274,1,71037),
(2106402,1397826402,4030871717,1371297,1,71037),
(2106403,1397826403,4030871717,1371298,1,71037),
(2106404,1397826404,4030871717,1371774,1,71037),
(2106405,1397826405,4030871717,1371784,1,71037),
(2106406,1397826406,4030871717,1372164,1,71037),
(2106407,1397826407,4030871717,1372287,1,71037),
(2106409,1397826409,4030871717,1372440,1,71037),
(2106411,1397826411,1720692227,205012,1,71037),
(2106412,1397826412,1720692227,252836,1,71037),
(2106414,1397826414,3764045193,8773,1,71037),
(2106415,1397826415,501138918,154395,1,71037),
(2106416,1397826416,501138918,154396,1,71037),
(2106417,1397826417,501138918,154410,1,71037),
(2106418,1397826418,501138918,154411,1,71037),
(2106419,1397826419,3322146344,331615,1,71037),
(2106420,1397826420,3322146344,331977,1,71037),
(2106421,1397826421,3322146344,722114,1,71037),
(2106422,1397826422,3322146344,722115,1,71037),
(2106424,1397826424,3322146344,853696,1,71037),
(2106439,1397826439,3322146344,861311,1,71037),
(2106440,1397826440,3322146344,876017,1,71037),
(2106441,1397826441,3322146344,876059,1,71037),
(2106442,1397826442,3322146344,876071,1,71037),
(2106443,1397826443,3322146344,876355,1,71037),
(2106444,1397826444,3322146344,876361,1,71037),
(2106445,1397826445,3322146344,876692,1,71037),
(2106447,1397826447,3322146344,876732,1,71037),
(2106449,1397826449,1187407512,1330858,1,71037),
(2106450,1397826450,1187407512,1330904,1,71037),
(2106451,1397826451,1187407512,1330916,1,71037),
(2106452,1397826452,1187407512,1331318,1,71037),
(2106453,1397826453,1187407512,1331324,1,71037),
(2106454,1397826454,1187407512,1331671,1,71037),
(2106456,1397826456,1187407512,1331727,1,71037),
(2106458,1397826458,3764692828,358799,1,71037),
(2106461,1397826461,48336690,58561,1,71037),
(2106462,1397826462,48336690,58562,1,71037),
(2106463,1397826463,4102286043,288500,1,71037),
(2106464,1397826464,666345498,541664,1,71037),
(2106465,1397826465,666345498,541693,1,71037),
(2106466,1397826466,666345498,541865,1,71037),
(2106467,1397826467,666345498,541869,1,71037),
(2106469,1397826469,240389885,7486,1,71037),
(2106470,1397826470,240389885,10177,1,71037);

-- 2026_11_27_90_hotfixes_forever_live_pushes_114379_114448
INSERT IGNORE INTO `expected_stat_mod` (`ID`, `CreatureHealthMod`, `PlayerHealthMod`, `CreatureAutoAttackDPSMod`, `CreatureArmorMod`, `PlayerManaMod`, `PlayerPrimaryStatMod`, `PlayerSecondaryStatMod`, `ArmorConstantMod`, `CreatureSpellDamageMod`, `VerifiedBuild`) VALUES
(536,1.3,1,1.15,1,1,1,1,1,1.15,71139);
INSERT IGNORE INTO `item` (`ID`, `ClassID`, `SubclassID`, `Material`, `InventoryType`, `SheatheType`, `ItemPetFoodID`, `SoundOverrideSubclassID`, `IconFileDataID`, `ItemGroupSoundsID`, `ContentTuningID`, `ModifiedCraftingReagentItemID`, `Unknown1200`, `CraftingQualityID`, `ItemSquishEraID`, `RecraftReagentCountPercentage`, `OrderSource`, `VerifiedBuild`) VALUES
(2892,0,8,3,0,0,0,-1,132290,17,0,0,0,0,0,0,0,71139),
(2893,0,8,3,0,0,0,-1,132290,17,0,0,0,0,0,0,0,71139),
(3775,0,8,3,0,0,0,-1,132274,17,0,0,0,0,0,0,0,71139),
(3776,0,8,3,0,0,0,-1,132274,17,0,0,0,0,0,0,0,71139),
(5237,0,8,3,0,0,0,-1,136066,17,0,0,0,0,0,0,0,71139),
(5530,15,0,7,0,0,0,-1,133587,7,0,0,0,0,0,0,0,71139),
(6947,0,8,3,0,0,0,-1,132273,17,0,0,0,0,0,0,0,71139),
(6949,0,8,3,0,0,0,-1,132273,17,0,0,0,0,0,0,0,71139),
(6950,0,8,3,0,0,0,-1,132273,17,0,0,0,0,0,0,0,71139),
(6951,0,8,3,0,0,0,-1,136066,17,0,0,0,0,0,0,0,71139),
(8198,4,3,5,9,0,0,-1,132605,10,0,0,0,0,0,0,0,71139),
(8926,0,8,3,0,0,0,-1,132273,17,0,0,0,0,0,0,0,71139),
(8927,0,8,3,0,0,0,-1,132273,17,0,0,0,0,0,0,0,71139),
(8928,0,8,3,0,0,0,-1,132273,17,0,0,0,0,0,0,0,71139),
(8984,0,8,3,0,0,0,-1,132290,17,0,0,0,0,0,0,0,71139),
(8985,0,8,3,0,0,0,-1,132290,17,0,0,0,0,0,0,0,71139),
(9186,0,8,3,0,0,0,-1,136066,17,0,0,0,0,0,0,0,71139),
(10918,0,8,3,0,0,0,-1,134197,17,0,0,0,0,0,0,0,71139),
(10920,0,8,3,0,0,0,-1,134197,17,0,0,0,0,0,0,0,71139),
(10921,0,8,3,0,0,0,-1,134197,17,0,0,0,0,0,0,0,71139),
(10922,0,8,3,0,0,0,-1,134197,17,0,0,0,0,0,0,0,71139),
(12610,4,4,6,3,0,0,-1,135054,10,0,0,0,0,0,0,0,71139),
(12611,4,4,6,8,0,0,-1,132582,11,0,0,0,0,0,0,0,71139),
(12613,4,4,6,5,0,0,-1,132746,11,0,0,0,0,0,0,0,71139),
(12614,4,4,6,7,0,0,-1,134584,11,0,0,0,0,0,0,0,71139),
(12806,12,0,1,0,0,0,-1,132739,9,0,0,0,0,0,0,0,71139),
(15053,4,2,8,5,0,0,-1,132722,7,0,0,0,0,0,0,0,71139),
(19325,4,0,3,11,0,0,-1,133377,14,0,0,0,0,0,0,0,71139),
(20844,0,8,3,0,0,0,-1,132290,17,0,0,0,0,0,0,0,71139),
(21563,4,0,4,11,0,0,-1,133376,14,0,0,0,0,0,0,0,71139),
(226374,0,8,3,0,0,0,-1,135935,17,0,0,0,0,0,0,0,71139),
(234444,0,8,3,0,0,0,-1,135935,17,0,0,0,0,0,0,0,71139);
INSERT IGNORE INTO `item_limit_category` (`ID`, `Name`, `Quantity`, `Flags`, `VerifiedBuild`) VALUES
(722,'Band of Don',1,1,71139);
INSERT IGNORE INTO `item_search_name` (`ID`, `Display`, `OverallQualityID`, `ExpansionID`, `MinFactionID`, `MinReputation`, `AllowableClass`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `RequiredAbility`, `ItemLevel`, `Flags1`, `Flags2`, `Flags3`, `Flags4`, `Flags5`, `AllowableRace1`, `AllowableRace2`, `VerifiedBuild`) VALUES
(8198,'Turtle Scale Bracers',2,0,0,0,-1,37,0,0,0,42,0,24580,0,32,0,-1,-1,71139),
(12610,'Runic Plate Shoulders',2,0,0,0,-1,55,0,0,0,60,0,24580,0,32,0,-1,-1,71139),
(12611,'Runic Plate Boots',2,0,0,0,-1,55,0,0,0,60,0,24580,0,32,0,-1,-1,71139),
(12613,'Runic Breastplate',2,0,0,0,-1,57,0,0,0,62,0,24580,0,32,0,-1,-1,71139),
(12614,'Runic Plate Leggings',2,0,0,0,-1,57,0,0,0,62,0,24580,0,32,0,-1,-1,71139),
(15053,'Volcanic Breastplate',2,0,0,0,-1,52,0,0,0,57,0,24580,0,32,0,-1,-1,71139);
INSERT IGNORE INTO `item_sparse` (`ID`, `Description`, `Display3`, `Display2`, `Display1`, `Display`, `ExpansionID`, `DmgVariance`, `LimitCategory`, `DurationInInventory`, `QualityModifier`, `BagFamily`, `StartQuestID`, `LanguageID`, `ItemRange`, `StatPercentageOfSocket1`, `StatPercentageOfSocket2`, `StatPercentageOfSocket3`, `StatPercentageOfSocket4`, `StatPercentageOfSocket5`, `StatPercentageOfSocket6`, `StatPercentageOfSocket7`, `StatPercentageOfSocket8`, `StatPercentageOfSocket9`, `StatPercentageOfSocket10`, `StatPercentEditor1`, `StatPercentEditor2`, `StatPercentEditor3`, `StatPercentEditor4`, `StatPercentEditor5`, `StatPercentEditor6`, `StatPercentEditor7`, `StatPercentEditor8`, `StatPercentEditor9`, `StatPercentEditor10`, `StatModifierBonusStat1`, `StatModifierBonusStat2`, `StatModifierBonusStat3`, `StatModifierBonusStat4`, `StatModifierBonusStat5`, `StatModifierBonusStat6`, `StatModifierBonusStat7`, `StatModifierBonusStat8`, `StatModifierBonusStat9`, `StatModifierBonusStat10`, `Stackable`, `MaxCount`, `MinReputation`, `RequiredAbility`, `AllowableRace1`, `AllowableRace2`, `SellPrice`, `BuyPrice`, `VendorStackCount`, `PriceVariance`, `PriceRandomValue`, `Flags1`, `Flags2`, `Flags3`, `Flags4`, `Flags5`, `FactionRelated`, `ModifiedCraftingReagentItemID`, `ContentTuningID`, `PlayerLevelToItemLevelCurveID`, `ItemLevelOffsetCurveID`, `ItemLevelOffsetItemLevel`, `ItemSquishEraID`, `ItemNameDescriptionID`, `RequiredTransmogHoliday`, `RequiredHoliday`, `GemProperties`, `SocketMatchEnchantmentId`, `TotemCategoryID`, `InstanceBound`, `ZoneBound1`, `ZoneBound2`, `ItemSet`, `LockID`, `PageID`, `ItemDelay`, `MinFactionID`, `RequiredSkillRank`, `RequiredSkill`, `ItemLevel`, `AllowableClass`, `ArtifactID`, `SpellWeight`, `SpellWeightCategory`, `SocketType1`, `SocketType2`, `SocketType3`, `SheatheType`, `Material`, `PageMaterialID`, `Bonding`, `DamageDamageType`, `ContainerSlots`, `RequiredPVPMedal`, `RequiredPVPRank`, `RequiredLevel`, `InventoryType`, `OverallQualityID`, `AmmunitionType`, `VerifiedBuild`) VALUES
(5530,'','','','','Blinding Powder',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,20,0,0,0,-1,-1,125,500,1,1,1,0,28676,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,34,-1,0,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,1,0,71139);
INSERT IGNORE INTO `name_gen` (`ID`, `Name`, `RaceID`, `Sex`, `NameType`, `VerifiedBuild`) VALUES
(1714,'Tontah',6,0,0,71139);
INSERT IGNORE INTO `quest_v2` (`ID`, `UniqueBitFlag`, `UiQuestDetailsTheme`, `VerifiedBuild`) VALUES
(86615,71191,0,71139);
INSERT IGNORE INTO `spell_aura_options` (`ID`, `DifficultyID`, `CumulativeAura`, `ProcCategoryRecovery`, `ProcChance`, `ProcCharges`, `SpellProcsPerMinuteID`, `ProcTypeMask1`, `ProcTypeMask2`, `SpellID`, `VerifiedBuild`) VALUES
(224162,0,0,0,100,1,0,81920,0,408501,71139);
INSERT IGNORE INTO `spell_effect` (`ID`, `EffectAura`, `DifficultyID`, `EffectIndex`, `Effect`, `EffectAmplitude`, `EffectAttributes`, `EffectAuraPeriod`, `EffectBonusCoefficient`, `EffectChainAmplitude`, `EffectChainTargets`, `EffectItemType`, `EffectMechanic`, `EffectPointsPerResource`, `EffectPosFacing`, `EffectRealPointsPerLevel`, `EffectTriggerSpell`, `BonusCoefficientFromAP`, `PvpMultiplier`, `Coefficient`, `Variance`, `ResourceCoefficient`, `GroupSizeBasePointsCoefficient`, `EffectBasePoints`, `ScalingClass`, `TargetNodeGraph`, `EffectMiscValue1`, `EffectMiscValue2`, `EffectRadiusIndex1`, `EffectRadiusIndex2`, `EffectSpellClassMask1`, `EffectSpellClassMask2`, `EffectSpellClassMask3`, `EffectSpellClassMask4`, `ImplicitTarget1`, `ImplicitTarget2`, `SpellID`, `VerifiedBuild`) VALUES
(680650,3,0,0,6,0,0,3000,0.1,1,0,0,0,0,0,1.3,0,0,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,6,0,3147,71139),
(690785,3,0,0,6,0,0,3000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,10,0,0,0,0,0,0,0,0,0,0,6,0,13318,71139),
(691227,3,0,0,6,0,0,1000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,23,0,0,0,0,0,0,0,0,0,0,6,0,14118,71139),
(693995,3,0,0,6,0,0,1000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,25,0,0,0,0,0,0,0,0,0,0,6,0,18200,71139),
(694467,3,0,0,6,0,0,6000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,17,0,0,0,0,0,0,0,0,0,0,6,0,16403,71139),
(694561,3,0,0,6,0,0,3000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,100,0,0,0,0,0,0,0,0,0,0,6,0,17153,71139),
(694856,3,0,0,6,0,0,3000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,31,0,0,0,0,0,0,0,0,0,0,6,0,17504,71139),
(695162,3,0,0,6,0,0,2000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,14,0,0,0,0,0,0,0,0,0,0,6,0,18202,71139),
(696164,3,0,0,6,0,0,1000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,10,0,0,0,0,0,0,0,0,0,0,6,0,18075,71139),
(699365,3,0,0,6,0,0,1000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,30,0,0,0,0,0,0,0,0,0,0,6,0,21949,71139),
(1315767,3,0,0,6,0,0,1000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,11,0,0,0,0,0,0,0,0,0,0,6,0,1294426,71139),
(1325622,3,0,0,6,0,0,1000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,14,0,0,0,0,0,0,0,0,0,0,6,0,1300787,71139),
(1334382,3,0,0,6,0,0,2000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,14,0,0,0,0,0,0,0,0,0,0,6,0,1306816,71139),
(1339152,3,0,0,6,0,0,2000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,7,0,0,0,0,0,0,0,0,0,0,6,0,1309967,71139),
(1355692,3,0,0,6,0,0,2000,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,20,0,0,0,0,0,0,0,0,0,0,6,0,1320824,71139);
INSERT IGNORE INTO `spell_interrupts` (`ID`, `DifficultyID`, `InterruptFlags`, `AuraInterruptFlags1`, `AuraInterruptFlags2`, `ChannelInterruptFlags1`, `ChannelInterruptFlags2`, `SpellID`, `VerifiedBuild`) VALUES
(246865,0,9,268435456,2,8,0,1309410,71139);
INSERT IGNORE INTO `spell_misc` (`ID`, `Attributes1`, `Attributes2`, `Attributes3`, `Attributes4`, `Attributes5`, `Attributes6`, `Attributes7`, `Attributes8`, `Attributes9`, `Attributes10`, `Attributes11`, `Attributes12`, `Attributes13`, `Attributes14`, `Attributes15`, `Attributes16`, `Attributes17`, `DifficultyID`, `CastingTimeIndex`, `DurationIndex`, `PvPDurationIndex`, `RangeIndex`, `SchoolMask`, `Speed`, `LaunchDelay`, `MinDuration`, `SpellIconFileDataID`, `ActiveIconFileDataID`, `ContentTuningID`, `ShowFutureSpellPlayerConditionID`, `SpellVisualScript`, `ActiveSpellVisualScript`, `SpellID`, `VerifiedBuild`) VALUES
(316214,65552,132096,0,0,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,6,0,0,7,1,0,0,0,136095,0,0,0,0,0,2641,71139),
(813545,65536,0,536870912,0,256,0,671088640,0,0,0,0,0,0,0,0,8192,0,0,1,0,0,6,32,0,0,0,136169,0,0,0,0,0,1260198,71139),
(869038,150994944,32,16384,65536,0,393224,4096,0,32,2048,4194304,67108864,0,2,0,8192,0,0,1,8,0,1,1,0,0,0,135934,0,0,0,0,0,1323377,71139),
(869053,150994944,32,16384,65536,0,393224,4096,0,32,2048,4194304,67108864,0,2,0,8192,0,0,1,8,0,1,1,0,0,0,135934,0,0,0,0,0,1323392,71139),
(874125,-2147221488,0,0,67108864,0,0,0,0,0,0,0,0,0,0,0,8192,0,0,1,21,0,1,1,0,0,0,366937,0,0,0,0,0,1328827,71139);
INSERT IGNORE INTO `spell_name` (`ID`, `Name`, `VerifiedBuild`) VALUES
(23529,'Horde Alterac Valley',71139),
(23534,'Alliance Alterac Valley',71139);
INSERT IGNORE INTO `summon_properties` (`ID`, `Control`, `Faction`, `Title`, `Slot`, `Flags1`, `Flags2`, `VerifiedBuild`) VALUES
(6837,1,0,2,2,2570,64,71139),
(6838,1,0,2,3,2570,64,71139);
INSERT IGNORE INTO `world_state_expression` (`ID`, `Expression`, `VerifiedBuild`) VALUES
(55278,'010276080000000501000000000000',71139);
INSERT IGNORE INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(2107000,1397827000,671633915,536,1,71139),
(2107008,1397827008,1344507586,5530,1,71139),
(2107035,1397827035,2075795121,722,1,71139),
(2107047,1397827047,2442913102,5530,1,71139),
(2107074,1397827074,4126835867,1714,1,71139),
(2107075,1397827075,986198281,86615,1,71139),
(2107077,1397827077,3776013982,23529,1,71139),
(2107078,1397827078,3776013982,23534,1,71139),
(2107089,1397827089,4096770149,224162,1,71139),
(2107099,1397827099,4030871717,680650,1,71139),
(2107100,1397827100,4030871717,690785,1,71139),
(2107101,1397827101,4030871717,691227,1,71139),
(2107104,1397827104,4030871717,693995,1,71139),
(2107105,1397827105,4030871717,694467,1,71139),
(2107106,1397827106,4030871717,694561,1,71139),
(2107107,1397827107,4030871717,694856,1,71139),
(2107108,1397827108,4030871717,695162,1,71139),
(2107109,1397827109,4030871717,696164,1,71139),
(2107111,1397827111,4030871717,699365,1,71139),
(2107120,1397827120,4030871717,1315767,1,71139),
(2107121,1397827121,4030871717,1325622,1,71139),
(2107122,1397827122,4030871717,1334382,1,71139),
(2107123,1397827123,4030871717,1339152,1,71139),
(2107125,1397827125,4030871717,1355692,1,71139),
(2107141,1397827141,1720692227,246865,1,71139),
(2107146,1397827146,3322146344,316214,1,71139),
(2107153,1397827153,3322146344,813545,1,71139),
(2107156,1397827156,3322146344,869038,1,71139),
(2107157,1397827157,3322146344,869053,1,71139),
(2107159,1397827159,3322146344,874125,1,71139),
(2107166,1397827166,1187407512,23529,1,71139),
(2107167,1397827167,1187407512,23534,1,71139),
(2107191,1397827191,868868520,6837,1,71139),
(2107192,1397827192,868868520,6838,1,71139),
(2107193,1397827193,492039028,55278,1,71139);
