-- Stormwind: Reginald Windsor (12580), who walks the player to the keep in The Great Masquerade (6403,
-- classic_npc_reginald_windsor). WoW Forever hotfix of 3 December 2026: he is immune to Sap and similar effects, so the
-- escort can no longer be stalled. He is only spawned for the escort (Squire Rowe summons him), so the immunity is on his
-- template: mechanics charm (1), disoriented (2), fear (5), sleep (10), stun (12), freeze (13), knockout (14),
-- polymorph (17), banish (18), horror (24) and sapped (30), mask 1090941990. Any immunities his template already has are
-- kept (the mask is added to them), in a row of his own (5000000 + entry, the range the vanilla immunities use).
-- Safe to run again.

REPLACE INTO `creature_immunities` (`ID`, `SchoolMask`, `DispelTypeMask`, `MechanicsMask`, `Effects`, `Auras`, `ImmuneAoE`, `ImmuneChain`, `Comment`)
SELECT 5000000 + t.`entry`, COALESCE(i.`SchoolMask`, 0), COALESCE(i.`DispelTypeMask`, 0), COALESCE(i.`MechanicsMask`, 0) | 1090941990,
    COALESCE(i.`Effects`, ''), COALESCE(i.`Auras`, ''), COALESCE(i.`ImmuneAoE`, 0), COALESCE(i.`ImmuneChain`, 0), CONCAT('Forever ', t.`name`, ': crowd control')
FROM `creature_template` t
LEFT JOIN `creature_immunities` i ON i.`ID` = t.`CreatureImmunitiesId`
WHERE t.`entry` = 12580;

UPDATE `creature_template` SET `CreatureImmunitiesId` = 5000000 + `entry` WHERE `entry` = 12580;
