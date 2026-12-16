-- Takes out the Rend town heralds of 2026_11_19_86. Since live's 9 December hotfix (2026_12_10_30) Warchief's Blessing and
-- Might of Stormwind reach players in the six capitals only, so a herald casting at the Crossroads, on the Razor Hill tower,
-- or a Stormwind Crier in Goldshire, Lakeshire or Sentinel Hill buffs nobody. Every world buff now goes out in the capitals
-- (classic_world_buffs, Classic.WorldBuffs.*). Thrall's own turn-in script still summons the Herald of Thrall at the
-- Crossroads; it stands there silent, as it did before 2026_11_19_86. Safe to run again.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4949 AND `source_type` = 0 AND `id` = 7;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 14394 AND `source_type` = 0 AND `id` IN (3, 4, 5);
DELETE FROM `smart_scripts` WHERE (`entryorguid` IN (10719, 269863) AND `source_type` = 0) OR (`entryorguid` IN (1071900, 26986300) AND `source_type` = 9);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (10719, 269863);
