-- Everlake: `creature_classic_melee` stays empty, so creatures keep hitting with Forever's own level, class and difficulty values
-- (decision of 9 November 2026). ForeverCore 0.1.43/0.1.44 changes that table in ten files (2026_12_12_36 to 2026_12_19_72): most of it
-- does nothing on an empty table, but some rows are inserted. They go again here, with the backup tables those files leave behind.
-- Safe to run again.
DELETE FROM `creature_classic_melee`;
DROP TABLE IF EXISTS `creature_classic_melee_backup_1219`;
DROP TABLE IF EXISTS `creature_classic_melee_backup_owc1219`;
DROP TABLE IF EXISTS `creature_classic_melee_backup_owcband`;
