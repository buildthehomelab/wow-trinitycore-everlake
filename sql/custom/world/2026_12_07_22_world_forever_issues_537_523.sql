-- ForeverCore issues fixed from data (Karrz1/ForeverCore issues #537 and #523).
--
-- #537 Night Elf Courier 268925 stands alive, while quest 86574 (and its text) treats him as a body to search. His one
-- spawn has no addon; other Forever corpses of the same kind (252155, 253372) lie dead through the permanent feign-death aura
-- 29266, so he gets the same aura on his template. No core script uses him. Safe to run again.
INSERT INTO `creature_template_addon` (`entry`, `auras`) VALUES (268925, '29266')
ON DUPLICATE KEY UPDATE `auras` = '29266';

-- #523 `.tele dalaran` used the Northrend Dalaran (map 571), which the Forever client does not show, so it put the player
-- under the ground. It now goes to the landing of Skyborne Dalaran on map 0 that the client's own teleport spell 1278902
-- uses (spell_target_position). DalaranCrater, CityOfDalaran and DalaranCityForever are left as they are.
UPDATE `game_tele` SET `map` = 0, `position_x` = 448.96, `position_y` = 439.35, `position_z` = 111.33, `orientation` = 1.37
WHERE `name` = 'Dalaran';

-- The NPCs under the city: 28 classic Dalaran Crater spawns (Dalaran Summoners, Theurgists, a Shield Guard, Elemental Slaves,
-- workers, rats, a Snapjaw, an Elder Gray Bear and a Giant Moss Creeper) stand 2 yards or more below the ground of Forever's
-- Dalaran, which now covers the crater (checked with Everlake's terrain and building floors). They can be neither seen nor
-- reached. Their kinds keep their other spawns. Spawns of the crater that stand on the ground stay.
DELETE FROM `creature_addon` WHERE `guid` IN (20016622,20016658,20016660,20016666,20016668,20016669,20016675,20016718,20016818,
  20016822,20016829,20016833,20016835,20016917,20016925,20016933,20016934,20016936,20016938,20016942,20016944,20016945,20016946,
  20016948,20016949,20016950,20017077,20017553);
DELETE FROM `creature` WHERE `guid` IN (20016622,20016658,20016660,20016666,20016668,20016669,20016675,20016718,20016818,
  20016822,20016829,20016833,20016835,20016917,20016925,20016933,20016934,20016936,20016938,20016942,20016944,20016945,20016946,
  20016948,20016949,20016950,20017077,20017553);
