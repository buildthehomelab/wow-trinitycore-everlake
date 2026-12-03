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

#ifndef TRINITYCORE_REAGENT_BANK_RULES_H
#define TRINITYCORE_REAGENT_BANK_RULES_H

#include "Define.h"
#include "ItemTemplate.h"
#include "Optional.h"
#include "SharedDefines.h"
#include <charconv>
#include <limits>
#include <map>
#include <string_view>
#include <system_error>

// Everlake: the reagent bank's rules that need no world (ReagentBankMgr holds the rest).
namespace Trinity::ReagentBank
{
    using Amounts = std::map<uint32, uint32>;               // item id -> count

    // The most items one command names; an addon message is 255 bytes, so a longer list never arrives whole anyway.
    constexpr std::size_t MaxItemsPerCommand = 80;

    // Categories are the trade goods subclasses. 0 (trade goods with no subclass) is filed under Other.
    constexpr bool IsCategory(uint32 category)
    {
        return category >= ITEM_SUBCLASS_PARTS && category <= ITEM_SUBCLASS_INSCRIPTION;
    }

    struct ItemFacts
    {
        uint32 Class = 0;
        uint32 SubClass = 0;
        uint32 MaxStack = 1;
        ItemBondingType Bonding = BIND_NONE;
        bool Conjured = false;
        bool Timed = false;
        bool Excluded = false;                              // reagent_bank_item says no
        bool Included = false;                              // reagent_bank_item says yes: skips the bonding rule
        uint32 ExtraCategory = 0;                           // found as a recipe reagent or skinning loot, or listed by hand
    };

    // The category an item is stored under, nothing when the bank does not take it. Conjured and timed items would stop expiring
    // in the bank; bound ones stay with their character because the bank is account-wide.
    inline Optional<uint32> GetCategory(ItemFacts const& item)
    {
        if (item.Excluded || item.MaxStack <= 1 || item.Conjured || item.Timed)
            return {};

        if (item.Bonding != BIND_NONE && item.Bonding != BIND_ON_EQUIP && item.Bonding != BIND_ON_USE && !item.Included)
            return {};

        if (item.ExtraCategory)
            return IsCategory(item.ExtraCategory) ? item.ExtraCategory : uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER);

        if (item.Class == ITEM_CLASS_GEM)
            return uint32(ITEM_SUBCLASS_JEWELCRAFTING);

        if (item.Class == ITEM_CLASS_TRADE_GOODS)
            return IsCategory(item.SubClass) ? item.SubClass : uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER);

        return {};
    }

    // The category of a recipe reagent that isn't a trade good (Black Diamond, Tough Ram Meat): the profession's own.
    constexpr uint32 GetCategoryForSkill(uint32 skill)
    {
        switch (skill)
        {
            case SKILL_COOKING:
                return ITEM_SUBCLASS_MEAT;
            case SKILL_JEWELCRAFTING:
                return ITEM_SUBCLASS_JEWELCRAFTING;
            case SKILL_ENCHANTING:
                return ITEM_SUBCLASS_ENCHANTING;
            case SKILL_ENGINEERING:
                return ITEM_SUBCLASS_PARTS;
            case SKILL_MINING:
            case SKILL_BLACKSMITHING:
                return ITEM_SUBCLASS_METAL_STONE;
            case SKILL_LEATHERWORKING:
            case SKILL_SKINNING:
                return ITEM_SUBCLASS_LEATHER;
            case SKILL_TAILORING:
                return ITEM_SUBCLASS_CLOTH;
            case SKILL_ALCHEMY:
            case SKILL_HERBALISM:
                return ITEM_SUBCLASS_HERB;
            default:
                return ITEM_SUBCLASS_TRADE_GOODS_OTHER;
        }
    }

    // Only Quest and Miscellaneous items become bankable by being a recipe's reagent: potions and food are reagents too, and
    // "deposit all" must not take them out of the bags.
    constexpr bool IsExtraReagentClass(uint32 itemClass)
    {
        return itemClass == ITEM_CLASS_QUEST || itemClass == ITEM_CLASS_MISCELLANEOUS;
    }

    // How much of count still fits next to stored.
    constexpr uint32 GetRoom(uint32 stored, uint32 count)
    {
        uint32 const room = std::numeric_limits<uint32>::max() - stored;
        return count < room ? count : room;
    }

    inline Optional<uint32> ParseNumber(std::string_view text)
    {
        uint32 value = 0;
        auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
        if (text.empty() || error != std::errc() || end != text.data() + text.size())
            return {};
        return value;
    }

    // "2589 20 2592 5" -> { 2589: 20, 2592: 5 }. The same item twice adds up. Nothing for anything malformed.
    inline Optional<Amounts> ParseAmounts(std::string_view text)
    {
        Amounts amounts;
        Optional<uint32> itemId;
        while (true)
        {
            std::size_t const begin = text.find_first_not_of(' ');
            if (begin == std::string_view::npos)
                break;

            text.remove_prefix(begin);
            std::string_view const token = text.substr(0, text.find(' '));
            text.remove_prefix(token.size());

            Optional<uint32> const number = ParseNumber(token);
            if (!number || !*number)
                return {};

            if (!itemId)
            {
                itemId = number;
                continue;
            }

            uint32& amount = amounts[*itemId];
            if (GetRoom(amount, *number) != *number)
                return {};

            amount += *number;
            itemId.reset();
            if (amounts.size() > MaxItemsPerCommand)
                return {};
        }

        if (itemId || amounts.empty())
            return {};

        return amounts;
    }
}

#endif // TRINITYCORE_REAGENT_BANK_RULES_H
