-- Everlake: Karrz 0.1.42 keeps the Legacy reset price in `character_classic_legacy_reset` (2026_12_08_00); Everlake kept it in
-- `character_legacy_reset` since 2026_11_17_46. Copy each character's last price and time over, so a reset after this update
-- still costs 10 gold more than the one before. The old table stays (nothing reads it any more). Safe to run again: a row the
-- new table already has (a reset made on the new code) is left as it is.
INSERT IGNORE INTO `character_classic_legacy_reset` (`guid`,`cost`,`time`)
SELECT `guid`, LEAST(`cost`, 4294967295), CAST(`time` AS SIGNED) FROM `character_legacy_reset`;
