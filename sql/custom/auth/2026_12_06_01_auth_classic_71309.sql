-- WoW Forever client 1.60.1.71309 (Battle.net update of 5 December 2026). The Everlake tracker shows its game data is the
-- same as 71139's, byte for byte (Blizzard changed the program alone); that day's hotfixes are in 2026_12_06_00.
-- This row lets bnetserver and worldserver accept that client; a realm takes it as its own build or through
-- Realm.AlsoAcceptBuilds. Its message numbers are handled per connection: 71309 clients get the 70790 numbering
-- (Classic.Build70790.FirstBuild = 70790 covers every later build) until a 71309 change is known.
-- No auth key is known for 71309: keep Network.SkipBuildAuthKeyCheck = 1 in worldserver.conf.
-- bnetserver and worldserver read build_info only at startup: restart both once after this update. Safe to run again.
DELETE FROM `build_info` WHERE `build`=71309;
INSERT INTO `build_info` (`build`,`majorVersion`,`minorVersion`,`bugfixVersion`,`hotfixVersion`) VALUES
(71309,1,60,1,NULL);
