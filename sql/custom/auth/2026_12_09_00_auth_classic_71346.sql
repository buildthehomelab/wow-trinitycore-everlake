-- WoW Forever client 1.60.1.71346 (Battle.net update of 9 December 2026, the day the first raids open). Against 71091 it
-- changes 84 client tables (rows only: every table keeps its layout hash and field count) and no map, terrain or model
-- file; Map.db2 drops one encrypted section (still 81 rows), likely Hyjal Summit (2981) and The Barrow Deeps (3052).
-- This row lets bnetserver and worldserver accept that client; a realm takes it as its own build or through
-- Realm.AlsoAcceptBuilds. Its message numbers are handled per connection: 71346 clients get the 70790 numbering
-- (Classic.Build70790.FirstBuild = 70790 covers every later build) until a 71346 change is known.
-- No auth key is known for 71346: keep Network.SkipBuildAuthKeyCheck = 1 in worldserver.conf.
-- bnetserver and worldserver read build_info only at startup: restart both once after this update. Safe to run again.
DELETE FROM `build_info` WHERE `build`=71346;
INSERT INTO `build_info` (`build`,`majorVersion`,`minorVersion`,`bugfixVersion`,`hotfixVersion`) VALUES
(71346,1,60,1,NULL);
