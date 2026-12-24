-- Client 1.60.1.71619: TACT key 8345 = DA0E7785727A0A65, which live now sends with its real bytes (public live hotfix cache, raidbots
-- mirror, 24 Dec 2026 00:32Z, TactKey record status valid). Until the client has it, whatever it encrypts in the client tables stays
-- hidden. Found with wow-project-everlake tools/live-hotfixes/tact_keys.py; the other eight real keys are already sent.
-- hotfix_data Id 4121003, UniqueId = 2059862016 + key id as in 2026_12_10_70. Safe to run again.
DELETE FROM `tact_key` WHERE `ID` = 8345;
INSERT INTO `tact_key` (`ID`,`Key1`,`Key2`,`Key3`,`Key4`,`Key5`,`Key6`,`Key7`,`Key8`,`Key9`,`Key10`,`Key11`,`Key12`,`Key13`,`Key14`,`Key15`,`Key16`,`VerifiedBuild`) VALUES
(8345,163,136,39,155,144,159,211,195,3,94,110,120,111,247,153,3,71619);
DELETE FROM `hotfix_data` WHERE `Id` = 4121003;
DELETE FROM `hotfix_data` WHERE `TableHash` = 3744420815 AND `RecordId` = 8345;
INSERT INTO `hotfix_data` (`Id`,`UniqueId`,`TableHash`,`RecordId`,`Status`,`VerifiedBuild`) VALUES
(4121003,2059870361,3744420815,8345,1,71619);
