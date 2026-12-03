-- Items the reagent bank (ReagentBankMgr) takes besides what it finds itself, and items it never takes. Safe to run again.
CREATE TABLE IF NOT EXISTS `reagent_bank_item` (
  `item` int unsigned NOT NULL,
  `category` tinyint unsigned NOT NULL COMMENT 'trade goods subclass to file it under, 0 = never takes it',
  `comment` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`item`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='reagent bank items';
INSERT IGNORE INTO `reagent_bank_item` (`item`, `category`, `comment`) VALUES
(18945, 11, 'Dark Iron Residue'),
(15420, 6, 'Ironfeather');
