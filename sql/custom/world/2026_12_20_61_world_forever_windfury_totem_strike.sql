-- Everlake: Windfury Totem's strike (8516, 10608, 10610) already gives its rage through classic_spell_sha_windfury_totem_strike
-- (2026_11_23_20_world_forever_windfury_totem_strike.sql). ForeverCore's classic_spell_sha_windfury_totem_attack does the same and is
-- not in this core, so no binding to it may stay. Safe to run again.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'classic_spell_sha_windfury_totem_attack';
