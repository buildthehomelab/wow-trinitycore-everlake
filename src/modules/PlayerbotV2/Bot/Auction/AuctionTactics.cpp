// AuctionTactics - see AuctionTactics.h.

#include "Bot/Auction/AuctionTactics.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "ItemTemplate.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "StringFormat.h"

#include <memory>
#include <mutex>
#include <unordered_map>

namespace Playerbot::AuctionTactics {

namespace {

struct ItemRows
{
    bool   never_sell = false;
    uint64 floor = 0;
    uint64 price = 0;
};

struct Table
{
    std::unordered_map<uint32, ItemRows> by_item;
    std::size_t rows = 0;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();

std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}

ItemRows const* RowsFor(Table const& t, uint32 item)
{
    auto it = t.by_item.find(item);
    return it == t.by_item.end() ? nullptr : &it->second;
}

} // namespace

void Load()
{
    auto table = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT item, kind, value FROM `{}`.playerbot_v2_auction_tactic WHERE enabled <> 0 ORDER BY id", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            uint32 const item = f[0].GetUInt32();
            std::string const kind = f[1].GetString();
            uint64 const value = f[2].GetUInt64();
            if (!sObjectMgr->GetItemTemplate(item))
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] auction tactic: item {} does not exist, row skipped.", item);
                continue;
            }
            ItemRows& r = table->by_item[item];
            if (kind == "never_sell")
                r.never_sell = true;
            else if (kind == "floor" && value > 0)
                r.floor = value;
            else if (kind == "price" && value > 0)
                r.price = value;
            else
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] auction tactic: item {} has unknown kind '{}' or no value, row skipped.",
                    item, kind);
                continue;
            }
            ++table->rows;
        } while (res->NextRow());
    }
    std::size_t const n = table->rows;
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(table);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} auction tactic row(s) for the bots.", n);
}

std::size_t Count()
{
    return Current()->rows;
}

bool NeverSell(uint32 item)
{
    auto t = Current();
    ItemRows const* r = RowsFor(*t, item);
    return r && r->never_sell;
}

uint64 FloorFor(uint32 item)
{
    auto t = Current();
    ItemRows const* r = RowsFor(*t, item);
    return r ? r->floor : 0;
}

uint64 PriceFor(uint32 item)
{
    auto t = Current();
    ItemRows const* r = RowsFor(*t, item);
    return r ? r->price : 0;
}

uint64 VendorFloor(uint32 item, uint32 house_id)
{
    ItemTemplate const* tpl = sObjectMgr->GetItemTemplate(item);
    if (!tpl)
        return 0;
    uint64 const sell = tpl->GetSellPrice();
    uint64 rate = 5;   // a faction house
    if (house_id)
        if (AuctionHouseEntry const* house = sAuctionHouseStore.LookupEntry(house_id))
            rate = house->DepositRate;
    uint64 const deposit = sell * rate * 12 / 100;   // 24 h = 12 periods of 2 h
    return sell + sell / 20 + deposit / 2;
}

} // namespace Playerbot::AuctionTactics
