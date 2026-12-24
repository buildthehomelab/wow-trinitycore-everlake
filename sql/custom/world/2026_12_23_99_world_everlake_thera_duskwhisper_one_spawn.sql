-- Thera Duskwhisper (268606, Winterspring) stood twice on the same spot: the world import places her with a measured height (guid
-- 920014005, quest 96265), and ForeverCore's 2026_12_13_55 adds her again half a yard away (guid 48188002, for quest 97267). The import's
-- spawn stays; both quests belong to the creature, not the spawn. Without the import's spawn, ForeverCore's stays. Safe to run again.
DELETE a FROM `creature` a JOIN `creature` b ON b.`guid` = 920014005 AND b.`id` = 268606 WHERE a.`guid` = 48188002 AND a.`id` = 268606;
