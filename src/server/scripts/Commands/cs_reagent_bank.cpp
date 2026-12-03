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

// Everlake: .rbank, the reagent bank (ReagentBankMgr). The Everlake add-on drives it over the hidden "TrinityCore" add-on channel
// and reads these lines (nothing else is sent to it):
//
//   RB:BANK:<at deposit npc>:<kinds>       then RB:B:<item>:<category>:<amount>...   then RB:END     the whole bank
//   RB:PRE:<at deposit npc>                then RB:P:<item>:<amount>...              then RB:END     what a deposit would take
//   RB:TX:<d|w>                            then RB:T:<item>:<amount>...              then RB:END     what moved
//   RB:AT:<at deposit npc>                 is an innkeeper or banker in reach
//   RB:OK:<text>, RB:ERR:<text>            for the player
//
// Typed into chat, only the texts show. Deposits need an innkeeper or a banker in reach; there is no automatic deposit.

#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "ItemTemplate.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "RBAC.h"
#include "ReagentBankMgr.h"
#include "StringFormat.h"
#include "WorldSession.h"

using namespace Trinity::ChatCommands;
namespace RB = Trinity::ReagentBank;

namespace
{
    // An add-on message holds 255 bytes, some of them the channel's own.
    constexpr std::size_t MaxLine = 200;

    bool IsAddon(ChatHandler* handler)
    {
        return dynamic_cast<AddonChannelCommandHandler*>(handler) != nullptr;
    }

    void SendLine(ChatHandler* handler, std::string_view line)
    {
        if (IsAddon(handler))
            handler->SendSysMessage(line);
    }

    void SendText(ChatHandler* handler, bool ok, std::string_view text)
    {
        if (IsAddon(handler))
            handler->SendSysMessage(Trinity::StringFormat("RB:{}:{}", ok ? "OK" : "ERR", text));
        else
            handler->SendSysMessage(text);
    }

    template <typename Format>
    void SendItems(ChatHandler* handler, std::string_view prefix, RB::Amounts const& items, Format format)
    {
        std::string line;
        for (auto const& [itemId, amount] : items)
        {
            std::string const part = format(itemId, amount);
            if (!line.empty() && line.size() + part.size() > MaxLine)
            {
                SendLine(handler, line);
                line.clear();
            }

            if (line.empty())
                line = prefix;

            line += part;
        }

        if (!line.empty())
            SendLine(handler, line);

        SendLine(handler, "RB:END");
    }

    void SendBank(ChatHandler* handler, Player* player)
    {
        RB::Amounts const& bank = sReagentBankMgr->GetBank(player);
        SendLine(handler, Trinity::StringFormat("RB:BANK:{}:{}", ReagentBankMgr::IsAtDepositNpc(player) ? 1 : 0, bank.size()));
        SendItems(handler, "RB:B", bank, [](uint32 itemId, uint32 amount)
        {
            uint32 const category = sReagentBankMgr->GetCategory(sObjectMgr->GetItemTemplate(itemId)).value_or(uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER));
            return Trinity::StringFormat(":{}:{}:{}", itemId, category, amount);
        });
    }

    std::string FormatItem(uint32 itemId, uint32 amount)
    {
        return Trinity::StringFormat(":{}:{}", itemId, amount);
    }

    uint64 GetTotal(RB::Amounts const& items)
    {
        uint64 total = 0;
        for (auto const& [itemId, amount] : items)
            total += amount;
        return total;
    }

    void SendMoved(ChatHandler* handler, bool deposit, RB::Amounts const& items)
    {
        SendLine(handler, deposit ? "RB:TX:d" : "RB:TX:w");
        SendItems(handler, "RB:T", items, FormatItem);
    }
}

class reagent_bank_commandscript : public CommandScript
{
public:
    reagent_bank_commandscript() : CommandScript("reagent_bank_commandscript") { }

    std::span<ChatCommandBuilder const> GetCommands() const override
    {
        static ChatCommandTable depositTable =
        {
            { "all",      HandleDepositAllCommand,       rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "category", HandleDepositCategoryCommand,  rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "items",    HandleDepositItemsCommand,     rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
        };
        static ChatCommandTable withdrawTable =
        {
            { "all",      HandleWithdrawAllCommand,      rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "category", HandleWithdrawCategoryCommand, rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "items",    HandleWithdrawItemsCommand,    rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
        };
        static ChatCommandTable rbankTable =
        {
            { "open",     HandleOpenCommand,             rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "at",       HandleAtCommand,               rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "preview",  HandlePreviewCommand,          rbac::RBAC_PERM_COMMAND_RBANK, Console::No },
            { "deposit",  depositTable },
            { "withdraw", withdrawTable },
        };
        static ChatCommandTable commandTable =
        {
            { "rbank", rbankTable },
        };
        return commandTable;
    }

    static Player* GetPlayer(ChatHandler* handler)
    {
        if (!sReagentBankMgr->IsEnabled())
        {
            SendText(handler, false, "The reagent bank is closed.");
            return nullptr;
        }

        return handler->GetSession()->GetPlayer();
    }

    static Player* GetDepositor(ChatHandler* handler)
    {
        Player* player = GetPlayer(handler);
        if (!player)
            return nullptr;

        if (!ReagentBankMgr::IsAtDepositNpc(player))
        {
            SendText(handler, false, "Visit an innkeeper or a banker to deposit reagents.");
            return nullptr;
        }

        // Traded items are handed over when both accept, whatever happened to them since.
        if (player->GetTradeData())
        {
            SendText(handler, false, "Finish or cancel the trade first.");
            return nullptr;
        }

        return player;
    }

    static void FinishDeposit(ChatHandler* handler, Player* player, RB::Amounts const& items)
    {
        SendMoved(handler, true, items);
        if (items.empty())
            SendText(handler, true, "Nothing in your bags goes in the reagent bank.");
        else
            SendText(handler, true, Trinity::StringFormat("Deposited {} reagents.", GetTotal(items)));
        SendBank(handler, player);
    }

    static void FinishWithdraw(ChatHandler* handler, Player* player, ReagentBankMgr::WithdrawResult const& result)
    {
        SendMoved(handler, false, result.Items);
        if (result.Items.empty())
            SendText(handler, !result.BagsFull, result.BagsFull ? "Your bags are full." : "Nothing to withdraw.");
        else
            SendText(handler, true, Trinity::StringFormat("Withdrew {} reagents.{}", GetTotal(result.Items), result.BagsFull ? " Your bags are full." : ""));
        SendBank(handler, player);
    }

    static bool HandleOpenCommand(ChatHandler* handler)
    {
        if (Player* player = GetPlayer(handler))
        {
            if (!IsAddon(handler))
                SendText(handler, true, Trinity::StringFormat("Your reagent bank holds {} reagents.", GetTotal(sReagentBankMgr->GetBank(player))));
            SendBank(handler, player);
        }
        return true;
    }

    static bool HandleAtCommand(ChatHandler* handler)
    {
        if (Player* player = GetPlayer(handler))
            SendLine(handler, ReagentBankMgr::IsAtDepositNpc(player) ? "RB:AT:1" : "RB:AT:0");
        return true;
    }

    static bool HandlePreviewCommand(ChatHandler* handler, Optional<uint32> category)
    {
        if (Player* player = GetPlayer(handler))
        {
            SendLine(handler, ReagentBankMgr::IsAtDepositNpc(player) ? "RB:PRE:1" : "RB:PRE:0");
            SendItems(handler, "RB:P", sReagentBankMgr->PreviewDeposit(player, category.value_or(0)), FormatItem);
        }
        return true;
    }

    static bool HandleDepositAllCommand(ChatHandler* handler)
    {
        if (Player* player = GetDepositor(handler))
            FinishDeposit(handler, player, sReagentBankMgr->Deposit(player, 0));
        return true;
    }

    static bool HandleDepositCategoryCommand(ChatHandler* handler, uint32 category)
    {
        if (!RB::IsCategory(category))
            return false;

        if (Player* player = GetDepositor(handler))
            FinishDeposit(handler, player, sReagentBankMgr->Deposit(player, category));
        return true;
    }

    static bool HandleDepositItemsCommand(ChatHandler* handler, Tail list)
    {
        Optional<RB::Amounts> const items = RB::ParseAmounts(list);
        if (!items)
            return false;

        if (Player* player = GetDepositor(handler))
            FinishDeposit(handler, player, sReagentBankMgr->DepositItems(player, *items));
        return true;
    }

    static bool HandleWithdrawAllCommand(ChatHandler* handler)
    {
        if (Player* player = GetPlayer(handler))
            FinishWithdraw(handler, player, sReagentBankMgr->WithdrawCategory(player, 0));
        return true;
    }

    static bool HandleWithdrawCategoryCommand(ChatHandler* handler, uint32 category)
    {
        if (!RB::IsCategory(category))
            return false;

        if (Player* player = GetPlayer(handler))
            FinishWithdraw(handler, player, sReagentBankMgr->WithdrawCategory(player, category));
        return true;
    }

    static bool HandleWithdrawItemsCommand(ChatHandler* handler, Tail list)
    {
        Optional<RB::Amounts> const items = RB::ParseAmounts(list);
        if (!items)
            return false;

        if (Player* player = GetPlayer(handler))
            FinishWithdraw(handler, player, sReagentBankMgr->Withdraw(player, *items));
        return true;
    }
};

class reagent_bank_worldscript : public WorldScript
{
public:
    reagent_bank_worldscript() : WorldScript("reagent_bank_worldscript") { }

    void OnStartup() override
    {
        sReagentBankMgr->Load();
    }
};

void AddSC_reagent_bank_commandscript()
{
    new reagent_bank_commandscript();
    new reagent_bank_worldscript();
}
