-- Riverglades 95642 Abominable Magics: binds Channeling 1287557 to classic_spell_forever_crystal_catalyst (classic_forever_quest_mechanics.cpp),
-- which gives the credit with the hit creature. Only the binding of Karrz1/ForeverCore 0.1.41 2026_12_03_44; its smart_scripts rows
-- change the rows of his 2026_12_03_40 and go with that file in the data port. Safe to run again.
DELETE FROM `spell_script_names` WHERE `spell_id`=1287557 AND `ScriptName`='classic_spell_forever_crystal_catalyst';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (1287557,'classic_spell_forever_crystal_catalyst');
