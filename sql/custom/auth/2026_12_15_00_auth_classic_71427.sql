-- WoW Forever client 1.60.1.71427 (Battle.net update after 12 December 2026). Against 71346 it changes 65 client tables (rows only:
-- every table keeps its layout hash and field count), five program files and one file under a key not yet published; no map,
-- terrain or model file. This row lets bnetserver and worldserver accept that client; a realm takes it as its own build or through
-- Realm.AlsoAcceptBuilds. Its message numbers are handled per connection: 71427 clients get the 70790 numbering
-- (Classic.Build70790.FirstBuild = 70790 covers every later build) until a 71427 change is known.
-- No auth key is known for 71427: keep Network.SkipBuildAuthKeyCheck = 1 in worldserver.conf.
-- bnetserver and worldserver read build_info only at startup: restart both once after this update. Safe to run again.
DELETE FROM `build_info` WHERE `build`=71427;
INSERT INTO `build_info` (`build`,`majorVersion`,`minorVersion`,`bugfixVersion`,`hotfixVersion`) VALUES
(71427,1,60,1,NULL);
