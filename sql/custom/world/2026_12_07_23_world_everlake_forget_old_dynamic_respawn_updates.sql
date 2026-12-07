-- Everlake: forget four update files that are no longer shipped.
-- The Everlake image applied its own dynamic respawn files (2026_11_09_00 .. 2026_11_14_00) until 2026-11-17, when Karrz 0.1.37's
-- respawn groups replaced them (2026_11_16_65_world_everlake_dynamic_respawn_off.sql). The updater still lists them as applied and
-- warns on every start that they are missing from the update directory. Their changes were undone by 2026_11_16_65; only the
-- bookkeeping rows remain. Safe to run again.

DELETE FROM `updates` WHERE `name` IN (
    '2026_11_09_00_world_dynamic_respawn.sql',
    '2026_11_13_00_world_dynamic_respawn_again.sql',
    '2026_11_13_01_world_dynamic_respawn_after_b5c98f7.sql',
    '2026_11_14_00_world_dynamic_respawn_after_karrz_0136.sql');
