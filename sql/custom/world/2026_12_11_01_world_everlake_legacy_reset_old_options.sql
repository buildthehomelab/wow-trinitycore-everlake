-- Everlake: Karrz 0.1.42 resets Legacy talents the live way (2026_12_11_02 to _04: "I wish to unlearn my class or legacy talents."
-- opens menu 4461, whose option 97000001 resets the Legacy trees). Our own reset options of 2026_11_17_46 (GossipOptionID
-- 97000000 + MenuID, one per class trainer menu, menu 4461 included) are replaced by it. They must go BEFORE 2026_12_11_02: ours
-- holds menu 4461's next option number, which 2026_12_11_02 inserts, so that insert would fail on the primary key.
-- Named to sort before 2026_12_11_02. Safe to run again.
DELETE FROM `gossip_menu_option` WHERE `GossipOptionID` BETWEEN 97000000 AND 97999999 AND `GossipOptionID` <> 97000001;
