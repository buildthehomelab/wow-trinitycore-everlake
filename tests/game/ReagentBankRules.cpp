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

#include "tc_catch2.h"
#include "ReagentBankRules.h"

namespace RB = Trinity::ReagentBank;

namespace
{
    RB::ItemFacts Item(uint32 itemClass, uint32 subClass, ItemBondingType bonding = BIND_NONE)
    {
        RB::ItemFacts facts;
        facts.Class = itemClass;
        facts.SubClass = subClass;
        facts.MaxStack = 20;
        facts.Bonding = bonding;
        return facts;
    }
}

TEST_CASE("Trade goods and gems that stack go in the reagent bank", "[ReagentBank]")
{
    REQUIRE(RB::GetCategory(Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_CLOTH)) == uint32(ITEM_SUBCLASS_CLOTH));
    REQUIRE(RB::GetCategory(Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_TRADE_GOODS)) == uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER));
    REQUIRE(RB::GetCategory(Item(ITEM_CLASS_GEM, 1)) == uint32(ITEM_SUBCLASS_JEWELCRAFTING));
    REQUIRE_FALSE(RB::GetCategory(Item(ITEM_CLASS_CONSUMABLE, 1)));
    REQUIRE_FALSE(RB::GetCategory(Item(ITEM_CLASS_QUEST, 0)));

    RB::ItemFacts single = Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_CLOTH);
    single.MaxStack = 1;
    REQUIRE_FALSE(RB::GetCategory(single));
}

TEST_CASE("Bound, conjured, timed and excluded items stay in the bags", "[ReagentBank]")
{
    REQUIRE_FALSE(RB::GetCategory(Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_CLOTH, BIND_ON_ACQUIRE)));
    REQUIRE_FALSE(RB::GetCategory(Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_CLOTH, BIND_QUEST)));
    REQUIRE_FALSE(RB::GetCategory(Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_CLOTH, BIND_BNET_ACCOUNT)));

    RB::ItemFacts facts = Item(ITEM_CLASS_TRADE_GOODS, ITEM_SUBCLASS_CLOTH, BIND_ON_ACQUIRE);
    facts.Included = true;
    REQUIRE(RB::GetCategory(facts) == uint32(ITEM_SUBCLASS_CLOTH));

    facts.Conjured = true;
    REQUIRE_FALSE(RB::GetCategory(facts));
    facts.Conjured = false;
    facts.Timed = true;
    REQUIRE_FALSE(RB::GetCategory(facts));
    facts.Timed = false;
    facts.Excluded = true;
    REQUIRE_FALSE(RB::GetCategory(facts));
}

TEST_CASE("A recipe reagent is filed under its profession", "[ReagentBank]")
{
    RB::ItemFacts meat = Item(ITEM_CLASS_QUEST, 0);
    meat.ExtraCategory = RB::GetCategoryForSkill(SKILL_COOKING);
    REQUIRE(RB::GetCategory(meat) == uint32(ITEM_SUBCLASS_MEAT));

    meat.ExtraCategory = 200;
    REQUIRE(RB::GetCategory(meat) == uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER));

    REQUIRE(RB::IsExtraReagentClass(ITEM_CLASS_MISCELLANEOUS));
    REQUIRE_FALSE(RB::IsExtraReagentClass(ITEM_CLASS_CONSUMABLE));
}

TEST_CASE("Item lists in .rbank commands", "[ReagentBank]")
{
    REQUIRE((RB::ParseAmounts("2589 20 2592 5") == RB::Amounts{ { 2589, 20 }, { 2592, 5 } }));
    REQUIRE((RB::ParseAmounts("  2589 20  2589 1 ") == RB::Amounts{ { 2589, 21 } }));
    for (char const* bad : { "", " ", "2589", "2589 0", "0 5", "2589 -1", "2589 x", "2589 20 2592", "2589 4294967296", "2589 4294967295 2589 1" })
        REQUIRE_FALSE(RB::ParseAmounts(bad).has_value());
}

TEST_CASE("A full stack count never wraps", "[ReagentBank]")
{
    REQUIRE(RB::GetRoom(0, 20) == 20);
    REQUIRE(RB::GetRoom(4294967290u, 20) == 5);
    REQUIRE(RB::GetRoom(4294967295u, 20) == 0);
}
