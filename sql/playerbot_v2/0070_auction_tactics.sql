-- Migration: 0070_auction_tactics
-- Date:    2026-11-29
-- Purpose: Per-item auction house instructions for the bots, kept in the shared DB so they can be changed without a rebuild
--          (`.playerbot reload` reads them). Bot/Auction/AuctionTactics.h loads the table, and the auction rules
--          (Bot/States/Rules/AuctionRules.cpp) read it.
--
--          playerbot_v2_auction_tactic
--            item     the item entry
--            kind     what the row says:
--                       never_sell  the bots never list it
--                       floor       the lowest per-unit price (copper) a bot lists it at, whatever the market
--                       price       the per-unit price (copper) a bot asks when no one else lists it (a cheaper listing in the
--                                   house still sets the ask, down to the floor)
--            value    copper per unit (0 for never_sell)
--            enabled  0 = leave the row out without deleting it
--            comment  for people reading the table
--
--          Without a row every listing already keeps above the item's vendor sell price plus the house's cut and half the 24 h
--          deposit (1.35x the vendor price at a faction house, 2.55x at a goblin house), and an item whose market is under the
--          bot's floor is not listed.
--          No rows yet: add them for items the realm wants kept rare or priced by hand.
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_auction_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_auction_tactic (
    id       INT UNSIGNED     NOT NULL AUTO_INCREMENT,
    item     INT UNSIGNED     NOT NULL,
    kind     VARCHAR(16)      NOT NULL,
    value    BIGINT UNSIGNED  NOT NULL DEFAULT 0,
    enabled  TINYINT UNSIGNED NOT NULL DEFAULT 1,
    comment  VARCHAR(255)     NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_item_kind (item, kind)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
