// AuctionTactics - per-item auction house instructions for the bots, from the shared DB table playerbot_v2_auction_tactic
// (migration 0070), and the vendor-price rules every listing follows.
//
// What a row can say (column `kind`, per item entry):
//   never_sell  the bots never list it (a reagent players want kept in the world, an item the realm wants rare)
//   floor       the lowest per-unit price (copper) a bot lists it at, whatever the market
//   price       the per-unit price (copper) a bot asks when no one else lists it (the market's own price wins when there is one)
//
// Without a row, the floor is the item's vendor sell price plus the deposit and the house's cut (VendorFloor): a listing that sells
// for less than a vendor pays is a loss, so when the cheapest listing is already under it the bot leaves the item for the vendor.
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

// Per unit: the vendor sell price with the deposit and cut on top (about a quarter), 0 for an item a vendor does not buy.
uint64 VendorFloor(uint32 item);

} // namespace Playerbot::AuctionTactics
