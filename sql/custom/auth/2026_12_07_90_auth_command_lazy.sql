-- .lazy [dps|tank|heal] (src/modules/LazyKey, LazyKey.Enable = 1): every player may use the one-button rotation.
-- 1007 = Command: lazy (RBAC_PERM_COMMAND_LAZY; Karrz1/ForeverCore #525 uses 1005, which is our .profession), 195 = Role: Player.
-- Safe to run again; harmless without the module.
DELETE FROM `rbac_linked_permissions` WHERE `id` = 195 AND `linkedId` = 1007;
DELETE FROM `rbac_permissions` WHERE `id` = 1007;
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES (1007, 'Command: lazy');
INSERT INTO `rbac_linked_permissions` (`id`, `linkedId`) VALUES (195, 1007);
