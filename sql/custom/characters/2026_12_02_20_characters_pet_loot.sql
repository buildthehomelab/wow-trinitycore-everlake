-- Pet looting (classic_pet_loot.cpp): an account that chose to turn it on or off in Options > AddOns > Everlake. No row is the
-- realm's default (PetLoot.DefaultOn). Safe to run again.
CREATE TABLE IF NOT EXISTS `account_pet_loot` (
  `accountId` int unsigned NOT NULL COMMENT 'account.id',
  `enabled` tinyint unsigned NOT NULL COMMENT '1 on, 0 off',
  PRIMARY KEY (`accountId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='pet looting on or off';
