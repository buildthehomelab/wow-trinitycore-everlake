-- Champions' Hall (Stormwind) and Hall of Legends (Orgrimmar): removes the two entrance teleports to the instanced halls,
-- maps 449 and 450. On WoW Forever the halls are part of the world map next to the capitals' Officer's Doors, and the
-- client has no AreaTrigger rows 2527 and 2532, so it shows no portal; crossing the old trigger still sent the player
-- into a copy of the hall that Forever does not have. The exits from the halls (2530, 2534) are kept.
-- From Karrz1/ForeverCore#519 (2026_12_05_03). Safe to run again.
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (2527, 2532);
