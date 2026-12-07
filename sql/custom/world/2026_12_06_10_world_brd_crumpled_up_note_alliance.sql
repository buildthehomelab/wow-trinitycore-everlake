-- Blackrock Depths: A Crumpled Up Note (11446) starts the Alliance quest A Crumpled Up Note (4264). WoW Forever hotfix of
-- 3 December 2026: it no longer drops for Horde players. The item has no faction flag, and the VMaNGOS loot conditions
-- (2026_10_11_17) gate the Anvilrage drops (8891-8900) only on quest 4242 being rewarded; no condition names the team,
-- and the drops the Everlake world import added (8889, 8890) have none at all. Every loot row of the note (creature and reference loot, whichever tables hold it)
-- now gets a team condition (CONDITION_TEAM 6, 469 = Alliance) in the same ElseGroup, so it adds to the conditions there.
-- Safe to run again.

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (1, 10) AND `SourceEntry` = 11446 AND `SourceId` = 0 AND `ElseGroup` = 0
    AND `ConditionTypeOrReference` = 6 AND `ConditionTarget` = 0 AND `ConditionValue1` = 469;

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT DISTINCT 1, `Entry`, 11446, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'A Crumpled Up Note - Alliance only'
FROM `creature_loot_template` WHERE `ItemType` = 0 AND `Item` = 11446;

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT DISTINCT 10, `Entry`, 11446, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'A Crumpled Up Note - Alliance only'
FROM `reference_loot_template` WHERE `ItemType` = 0 AND `Item` = 11446;

-- The note STARTS its quest, so no quest ever needs it: a quest-required row (the Everlake import's 8889/8890) never drops.
UPDATE `creature_loot_template` SET `QuestRequired` = 0 WHERE `ItemType` = 0 AND `Item` = 11446 AND `QuestRequired` <> 0;
UPDATE `reference_loot_template` SET `QuestRequired` = 0 WHERE `ItemType` = 0 AND `Item` = 11446 AND `QuestRequired` <> 0;
