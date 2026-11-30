// AuctionTactics - per-item auction house instructions for the bots, from the shared DB table playerbot_v2_auction_tactic
// (migration 0070), and the vendor-price rules every listing follows.
//
// What a row can say (column `kind`, per item entry):
//   never_sell  the bots never list it (a reagent players want kept in the world, an item the realm wants rare)
//   floor       the lowest per-unit price (copper) a bot lists it at, whatever the market
//   price       the per-unit price (copper) a bot asks when no one else lists it (the market's own price wins when there is one)
//
// Without a row, the floor is the item's vendor sell price plus the house's cut and the deposit risk (VendorFloor): a listing that
// nets less than a vendor pays is a loss, so when the cheapest listing is already under the bot's floor it does not list.
// The lookups are thread-safe (the auction rules run on the bot workers).

#pragma once

#include "Define.h"

namespace Playerbot::AuctionTactics {

void Load();
std::size_t Count();

bool NeverSell(uint32 item);
// The row's floor / price per unit, 0 when none.
uint64 FloorFor(uint32 item);
uint64 PriceFor(uint32 item);

// Per unit, at auction house `house_id` (AuctionHouse.db2; 0 = a faction house): the vendor sell price, the house's 5% cut, and half
// the 24 h deposit (DepositRate % of the vendor price every 2 h, kept by the house when the listing does not sell: about one in two
// does). A faction house (rate 5): 1.35x the vendor price; a goblin house (rate 25): 2.55x. 0 for an item a vendor does not buy.
uint64 VendorFloor(uint32 item, uint32 house_id = 0);

} // namespace Playerbot::AuctionTactics
