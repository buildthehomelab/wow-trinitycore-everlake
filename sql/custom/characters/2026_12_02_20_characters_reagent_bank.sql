-- The reagent bank (ReagentBankMgr): one per game account. Kept in memory while the server runs. Safe to run again.
CREATE TABLE IF NOT EXISTS `account_reagent_bank` (
  `account` int unsigned NOT NULL COMMENT 'auth account.id',
  `item` int unsigned NOT NULL,
  `amount` int unsigned NOT NULL,
  PRIMARY KEY (`account`,`item`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='reagent bank (.rbank)';
