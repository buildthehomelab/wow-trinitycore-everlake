-- Transmogrifiers Fyrenz Vishonar (270581) and Mon'ye (270582) greet the player but offer no transmogrification.
-- Karrz1/Karrz-playerbots-wow-forever issue #49. World data 2026_11_28_115 gave each a menu of its own (2998112, 2998113) with
-- only the greeting, so the window shows the text and nothing to click. They now use menu 44189, the one Spellweaver Thaldris
-- (270513) has from live: the same greeting (BroadcastText 321055) and "I want to transmogrify my gear." (OptionNpc 34,
-- transmogrify). Karrz made the same fix. The empty menus stay; nothing points at them. Safe to run again.
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (270581, 270582);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(270581, 44189, 71139), -- Fyrenz Vishonar
(270582, 44189, 71139); -- Mon'ye
