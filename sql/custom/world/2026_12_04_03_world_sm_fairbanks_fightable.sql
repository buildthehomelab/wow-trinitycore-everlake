-- Scarlet Monastery: High Inquisitor Fairbanks (4542) is a boss you fight in Classic. The baseline row carries the retail
-- "lying on the altar" body (unit_flags 0x22040000 = PREVENT_EMOTES, UNINTERACTIBLE, STUNNED; unit_flags3 1 = UNIT_FLAG3_UNK0, set with that body),
-- so he could never be attacked and the Cathedral encounter (classic_instance_scarlet_monastery, CSM_ENC_FAIRBANKS)
-- could not finish. Live WoW Forever kills him: Wowhead's Forever database lists his drops over kills (our
-- 2026_11_21_50 file). His script (classic_boss_high_inquisitor_fairbanks) fights and turns friendly only after the
-- Ashbringer event; npcflag (gossip) is left as is, since the gossip conditions gate it. Reported in Karrz1/ForeverCore #508.

UPDATE `creature_template` SET `unit_flags` = 0, `unit_flags3` = 0 WHERE `entry` = 4542;
