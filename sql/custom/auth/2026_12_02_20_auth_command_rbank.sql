-- .rbank (cs_reagent_bank.cpp): the reagent bank, for every player.
-- 1006 = Command: rbank (RBAC_PERM_COMMAND_RBANK), 195 = Role: Player. Safe to run again.
INSERT IGNORE INTO `rbac_permissions` (`id`, `name`) VALUES (1006, 'Command: rbank');
INSERT IGNORE INTO `rbac_linked_permissions` (`id`, `linkedId`) VALUES (195, 1006);
