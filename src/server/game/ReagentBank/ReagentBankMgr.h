/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TRINITYCORE_REAGENT_BANK_MGR_H
#define TRINITYCORE_REAGENT_BANK_MGR_H

#include "DatabaseEnvFwd.h"
#include "ReagentBankRules.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Item;
class Player;

// Everlake: an account-wide bank for crafting materials (ReagentBank.* in worldserver.conf, .rbank, the Everlake add-on), after
// mod-reagent-bank-account on Evermore. Depositing needs an innkeeper or a banker in reach; looking and withdrawing work anywhere.
//
// Banks are kept in memory once read, and every change is written in one transaction with the player's bags, so a crash can
// neither double nor lose items. World thread only (the .rbank command arrives in a thread-unsafe opcode).
class TC_GAME_API ReagentBankMgr
{
public:
    using Amounts = Trinity::ReagentBank::Amounts;

    struct WithdrawResult
    {
        Amounts Items;
        bool BagsFull = false;
    };

    static ReagentBankMgr* instance();

    // Config and the list of bankable items; after the item, quest, spell and loot data are loaded.
    void Load();

    bool IsEnabled() const { return _enabled; }

    // An innkeeper or a banker the player can talk to from where they stand.
    static bool IsAtDepositNpc(Player* player);

    Optional<uint32> GetCategory(ItemTemplate const* itemTemplate) const;
    Amounts const& GetBank(Player const* player);

    // What a deposit of everything (category 0) or of one category would take.
    Amounts PreviewDeposit(Player* player, uint32 category);
    Amounts Deposit(Player* player, uint32 category);
    Amounts DepositItems(Player* player, Amounts const& requested);

    WithdrawResult Withdraw(Player* player, Amounts const& requested);
    WithdrawResult WithdrawCategory(Player* player, uint32 category);       // category 0: everything

private:
    ReagentBankMgr() = default;

    void LoadItemList();
    void LoadRecipeReagents();
    void LoadSkinningLoot();

    Amounts& GetOrLoadBank(Player const* player);
    bool CanDeposit(Player* player, Item const* item, uint32 category, bool bulk) const;
    std::vector<Item*> GetDepositableItems(Player* player, uint32 category, bool bulk) const;
    static void AppendChange(CharacterDatabaseTransaction trans, uint32 accountId, uint32 itemId, uint32 amount);
    void Commit(Player* player, Amounts const& bank, Amounts const& changed);

    bool _enabled = true;
    std::unordered_map<uint32 /*account*/, Amounts> _banks;
    std::unordered_map<uint32 /*item*/, uint32 /*category*/> _extraItems;
    std::unordered_set<uint32> _included;
    std::unordered_set<uint32> _excluded;
};

#define sReagentBankMgr ReagentBankMgr::instance()

#endif // TRINITYCORE_REAGENT_BANK_MGR_H
