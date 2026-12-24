-- Everlake: Revelation (weapon enchant 1248806) keeps one script. ForeverCore's 2026_12_19_55 binds classic_spell_item_revelation, whose
-- roll follows newer combat-log counts (one roll per cast, less for low ranks); ours, classic_spell_enchant_revelation
-- (2026_11_17_10), left the core, so its binding goes. With both, one hit would have rolled twice. Safe to run again.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'classic_spell_enchant_revelation';
