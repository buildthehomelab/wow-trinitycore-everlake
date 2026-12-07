-- Summon Hawk: "Only 2 hawks can be active at once". The second hawk is summoned by 1312637 (SummonProperties 6838, totem slot 3);
-- classic_spell_hun_summon_hawk_missile now picks it when slot 2 holds a hawk. The second hawk gets the same send-at-the-enemy script.
-- Ported from Karrz's ForeverCore 0.1.41 (2026_11_30_90). Safe to run again.
DELETE FROM `spell_script_names` WHERE `spell_id`=1312637 AND `ScriptName`='classic_spell_hun_summon_hawk_assault';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1312637, 'classic_spell_hun_summon_hawk_assault');
