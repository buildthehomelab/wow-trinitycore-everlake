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

#include "ReagentBankMgr.h"
#include "CellImpl.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "GridNotifiersImpl.h"
#include "Item.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "WorldSession.h"
#include <algorithm>

namespace RB = Trinity::ReagentBank;

namespace
{
    // Mages cast Slow Fall with a Light Feather, so bulk deposits leave them in the bags.
    constexpr uint32 ITEM_LIGHT_FEATHER = 17056;

    // Wide enough for the largest innkeeper; GetNPCIfCanInteractWith then holds every one to talking distance.
    constexpr float DepositNpcSearchRange = 20.0f;

    bool IsNeededByActiveQuest(Player* player, uint32 itemId)
    {
        for (auto const& [questId, status] : player->getQuestStatusMap())
        {
            if (status.Status != QUEST_STATUS_INCOMPLETE && status.Status != QUEST_STATUS_COMPLETE)
                continue;

            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest)
                continue;

            for (QuestObjective const& objective : quest->GetObjectives())
                if (objective.Type == QUEST_OBJECTIVE_ITEM && uint32(objective.ObjectID) == itemId)
                    return true;
        }

        return false;
    }
}

ReagentBankMgr* ReagentBankMgr::instance()
{
    static ReagentBankMgr instance;
    return &instance;
}

void ReagentBankMgr::Load()
{
    uint32 const oldMSTime = getMSTime();

    _enabled = sConfigMgr->GetBoolDefault("ReagentBank.Enable", true);
    _extraItems.clear();
    _included.clear();
    _excluded.clear();
    if (!_enabled)
        return;

    // In this order: what is listed by hand wins, then the profession that uses an item, then the corpse it comes from.
    LoadItemList();
    LoadRecipeReagents();
    LoadSkinningLoot();

    TC_LOG_INFO("server.loading", ">> Reagent bank: {} bankable items besides trade goods and gems, {} excluded in {} ms",
        _extraItems.size(), _excluded.size(), GetMSTimeDiffToNow(oldMSTime));
}

void ReagentBankMgr::LoadItemList()
{
    QueryResult result = WorldDatabase.Query("SELECT item, category FROM reagent_bank_item");
    if (!result)
        return;

    do
    {
        Field* fields = result->Fetch();
        uint32 const itemId = fields[0].GetUInt32();
        uint32 const category = fields[1].GetUInt8();

        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
        if (!itemTemplate)
        {
            TC_LOG_ERROR("sql.sql", "Table `reagent_bank_item` lists item {}, which does not exist, skipped.", itemId);
            continue;
        }

        if (!category)
        {
            _excluded.insert(itemId);
            continue;
        }

        _extraItems[itemId] = RB::IsCategory(category) ? category : uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER);
        _included.insert(itemId);
    } while (result->NextRow());
}

// Many classic reagents are Quest or Miscellaneous items. Those a profession recipe uses are filed under the profession that
// uses them most; which recipes a player knows doesn't matter.
void ReagentBankMgr::LoadRecipeReagents()
{
    std::unordered_map<uint32 /*item*/, std::map<uint32 /*skill*/, uint32 /*recipes*/>> recipes;
    for (SkillLineAbilityEntry const* ability : sSkillLineAbilityStore)
    {
        SkillLineEntry const* skillLine = sSkillLineStore.LookupEntry(ability->SkillLine);
        if (!skillLine || (skillLine->CategoryID != SKILL_CATEGORY_PROFESSION && skillLine->CategoryID != SKILL_CATEGORY_SECONDARY))
            continue;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(ability->Spell, DIFFICULTY_NONE);
        if (!spellInfo)
            continue;

        for (int32 reagent : spellInfo->Reagent)
        {
            ItemTemplate const* itemTemplate = reagent > 0 ? sObjectMgr->GetItemTemplate(reagent) : nullptr;
            if (itemTemplate && RB::IsExtraReagentClass(itemTemplate->GetClass()))
                ++recipes[itemTemplate->GetId()][skillLine->ParentSkillLineID ? skillLine->ParentSkillLineID : skillLine->ID];
        }
    }

    for (auto const& [itemId, skills] : recipes)
    {
        auto most = std::ranges::max_element(skills, {}, [](auto const& skill) { return skill.second; });
        _extraItems.try_emplace(itemId, RB::GetCategoryForSkill(most->first));
    }
}

// Everything skinned (or herbed, mined or salvaged) off a corpse, whatever its item class. Left out: consumables, grey vendor
// trash, and the objectives of one-time quests, which belong in the bags until the quest is picked up.
void ReagentBankMgr::LoadSkinningLoot()
{
    std::unordered_set<uint32> oneTimeQuestItems, repeatableQuestItems;
    for (auto const& [questId, quest] : sObjectMgr->GetQuestTemplates())
        for (QuestObjective const& objective : quest->GetObjectives())
            if (objective.Type == QUEST_OBJECTIVE_ITEM)
                (quest->IsRepeatable() || quest->IsDailyOrWeekly() ? repeatableQuestItems : oneTimeQuestItems).insert(objective.ObjectID);

    // Follows references (ItemType 1); UNION drops repeated rows and the depth cap ends a reference loop.
    QueryResult result = WorldDatabase.PQuery(
        "WITH RECURSIVE corpse (loot, flags) AS ("
            "SELECT SkinLootID, BIT_OR(TypeFlags) FROM creature_template_difficulty WHERE SkinLootID <> 0 GROUP BY SkinLootID), "
        "l (itemType, item, flags, depth) AS ("
            "SELECT s.ItemType, s.Item, CAST(COALESCE(c.flags, 0) & {} AS UNSIGNED), 0 FROM skinning_loot_template s LEFT JOIN corpse c ON c.loot = s.Entry "
            "UNION "
            "SELECT r.ItemType, r.Item, l.flags, l.depth + 1 FROM l JOIN reference_loot_template r ON r.Entry = l.item "
            "WHERE l.itemType = 1 AND l.depth < 5) "
        "SELECT item, CAST(BIT_OR(flags) AS UNSIGNED) FROM l WHERE itemType = 0 GROUP BY item",
        uint32(CREATURE_TYPE_FLAG_SKIN_WITH_HERBALISM | CREATURE_TYPE_FLAG_SKIN_WITH_MINING | CREATURE_TYPE_FLAG_SKIN_WITH_ENGINEERING));
    if (!result)
        return;

    do
    {
        Field* fields = result->Fetch();
        uint32 const itemId = fields[0].GetUInt32();
        uint64 const flags = fields[1].GetUInt64();

        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
        if (!itemTemplate || itemTemplate->GetClass() == ITEM_CLASS_TRADE_GOODS || itemTemplate->GetClass() == ITEM_CLASS_CONSUMABLE
            || itemTemplate->GetQuality() == ITEM_QUALITY_POOR)
            continue;

        if (oneTimeQuestItems.contains(itemId) && !repeatableQuestItems.contains(itemId))
            continue;

        uint32 category = ITEM_SUBCLASS_LEATHER;
        if (flags & CREATURE_TYPE_FLAG_SKIN_WITH_HERBALISM)
            category = ITEM_SUBCLASS_HERB;
        else if (flags & CREATURE_TYPE_FLAG_SKIN_WITH_MINING)
            category = ITEM_SUBCLASS_METAL_STONE;
        else if (flags & CREATURE_TYPE_FLAG_SKIN_WITH_ENGINEERING)
            category = ITEM_SUBCLASS_PARTS;

        _extraItems.try_emplace(itemId, category);
    } while (result->NextRow());
}

bool ReagentBankMgr::IsAtDepositNpc(Player* player)
{
    if (!player->IsInWorld() || !player->IsAlive())
        return false;

    constexpr NPCFlags depositNpcs = NPCFlags(UNIT_NPC_FLAG_INNKEEPER | UNIT_NPC_FLAG_BANKER);

    std::vector<Creature*> creatures;
    auto check = [player](Creature* creature)
    {
        return creature->HasNpcFlag(depositNpcs) && creature->IsWithinDistInMap(player, DepositNpcSearchRange);
    };
    Trinity::CreatureListSearcher searcher(player, creatures, check);
    Cell::VisitGridObjects(player, searcher, DepositNpcSearchRange);

    return std::ranges::any_of(creatures, [player](Creature* creature)
    {
        return player->GetNPCIfCanInteractWith(creature->GetGUID(), depositNpcs, UNIT_NPC_FLAG_2_NONE) != nullptr;
    });
}

Optional<uint32> ReagentBankMgr::GetCategory(ItemTemplate const* itemTemplate) const
{
    if (!itemTemplate)
        return {};

    RB::ItemFacts facts;
    facts.Class = itemTemplate->GetClass();
    facts.SubClass = itemTemplate->GetSubClass();
    facts.MaxStack = itemTemplate->GetMaxStackSize();
    facts.Bonding = itemTemplate->GetBonding();
    facts.Conjured = itemTemplate->HasFlag(ITEM_FLAG_CONJURED);
    facts.Timed = itemTemplate->GetDuration() != 0;
    facts.Excluded = _excluded.contains(itemTemplate->GetId());
    facts.Included = _included.contains(itemTemplate->GetId());
    if (auto itr = _extraItems.find(itemTemplate->GetId()); itr != _extraItems.end())
        facts.ExtraCategory = itr->second;

    return RB::GetCategory(facts);
}

ReagentBankMgr::Amounts& ReagentBankMgr::GetOrLoadBank(Player const* player)
{
    uint32 const accountId = player->GetSession()->GetAccountId();
    auto [itr, isNew] = _banks.try_emplace(accountId);
    if (isNew)
    {
        if (QueryResult result = CharacterDatabase.PQuery("SELECT item, amount FROM account_reagent_bank WHERE account = {} AND amount > 0", accountId))
        {
            do
            {
                Field* fields = result->Fetch();
                itr->second[fields[0].GetUInt32()] = fields[1].GetUInt32();
            } while (result->NextRow());
        }
    }

    return itr->second;
}

ReagentBankMgr::Amounts const& ReagentBankMgr::GetBank(Player const* player)
{
    return GetOrLoadBank(player);
}

bool ReagentBankMgr::CanDeposit(Player* player, Item const* item, uint32 category, bool bulk) const
{
    // A stack in a trade window still goes to the trade partner; a wrapped, refundable or opened one is more than its item id.
    if (item->IsInTrade() || item->IsWrapped() || item->IsRefundable() || item->IsBOPTradeable() || item->m_lootGenerated)
        return false;

    if (item->IsSoulBound() && !_included.contains(item->GetEntry()))
        return false;

    Optional<uint32> const itemCategory = GetCategory(item->GetTemplate());
    if (!itemCategory || (category && *itemCategory != category))
        return false;

    if (bulk && item->GetEntry() == ITEM_LIGHT_FEATHER && player->GetClass() == CLASS_MAGE)
        return false;

    return !IsNeededByActiveQuest(player, item->GetEntry());
}

std::vector<Item*> ReagentBankMgr::GetDepositableItems(Player* player, uint32 category, bool bulk) const
{
    std::vector<Item*> items;
    // the reagent bag (slot 34) is its own location, outside the backpack and the four bag slots
    player->ForEachItem(ItemSearchLocation::Inventory | ItemSearchLocation::ReagentBank, [&](Item* item)
    {
        if (CanDeposit(player, item, category, bulk))
            items.push_back(item);

        return ItemSearchCallbackResult::Continue;
    });

    return items;
}

ReagentBankMgr::Amounts ReagentBankMgr::PreviewDeposit(Player* player, uint32 category)
{
    Amounts preview;
    for (Item const* item : GetDepositableItems(player, category, true))
        preview[item->GetEntry()] += item->GetCount();

    return preview;
}

ReagentBankMgr::Amounts ReagentBankMgr::Deposit(Player* player, uint32 category)
{
    Amounts& bank = GetOrLoadBank(player);
    Amounts deposited;
    for (Item* item : GetDepositableItems(player, category, true))
    {
        uint32 const itemId = item->GetEntry();
        uint32 const count = item->GetCount();
        uint32& stored = bank[itemId];
        if (RB::GetRoom(stored, count) != count)
            continue;

        stored += count;
        deposited[itemId] += count;
        player->DestroyItem(item->GetBagSlot(), item->GetSlot(), true);
    }

    Commit(player, bank, deposited);
    return deposited;
}

ReagentBankMgr::Amounts ReagentBankMgr::DepositItems(Player* player, Amounts const& requested)
{
    Amounts& bank = GetOrLoadBank(player);
    Amounts deposited;
    for (Item* item : GetDepositableItems(player, 0, false))
    {
        uint32 const itemId = item->GetEntry();
        auto request = requested.find(itemId);
        if (request == requested.end() || deposited[itemId] >= request->second)
            continue;

        uint32& stored = bank[itemId];
        uint32 const take = RB::GetRoom(stored, std::min(item->GetCount(), request->second - deposited[itemId]));
        if (!take)
            continue;

        stored += take;
        deposited[itemId] += take;

        uint32 remaining = take;
        player->DestroyItemCount(item, remaining, true);
    }

    std::erase_if(deposited, [](auto const& item) { return !item.second; });
    Commit(player, bank, deposited);
    return deposited;
}

ReagentBankMgr::WithdrawResult ReagentBankMgr::Withdraw(Player* player, Amounts const& requested)
{
    Amounts& bank = GetOrLoadBank(player);
    WithdrawResult result;
    for (auto const& [itemId, amount] : requested)
    {
        auto stored = bank.find(itemId);
        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
        if (stored == bank.end() || !itemTemplate)
            continue;

        uint32 remaining = std::min(amount, stored->second);
        uint32 const maxStack = std::max<uint32>(itemTemplate->GetMaxStackSize(), 1);
        while (remaining)
        {
            uint32 count = std::min(remaining, maxStack);
            uint32 noSpace = 0;
            ItemPosCountVec dest;
            InventoryResult const msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, count, &noSpace);
            count -= std::min(noSpace, count);
            if (msg != EQUIP_ERR_OK && (!count || dest.empty()))
            {
                player->SendEquipError(msg, nullptr, nullptr, itemId);
                result.BagsFull = true;
                break;
            }

            // Moved like an item out of the character's own bank: quests count it, "obtain" achievements don't see it as new.
            Item* item = Item::CreateItem(itemId, count, ItemContext::NONE, player);
            if (!item)
                break;

            item = player->StoreItem(dest, item, true);
            player->ItemAddedQuestCheck(itemId, count);
            player->SendNewItem(item, count, true, false);

            stored->second -= count;
            remaining -= count;
            result.Items[itemId] += count;
            if (msg != EQUIP_ERR_OK)
            {
                player->SendEquipError(msg, nullptr, nullptr, itemId);
                result.BagsFull = true;
                break;
            }
        }
    }

    Commit(player, bank, result.Items);
    std::erase_if(bank, [](auto const& item) { return !item.second; });
    return result;
}

ReagentBankMgr::WithdrawResult ReagentBankMgr::WithdrawCategory(Player* player, uint32 category)
{
    Amounts requested;
    for (auto const& [itemId, amount] : GetOrLoadBank(player))
        if (!category || GetCategory(sObjectMgr->GetItemTemplate(itemId)).value_or(uint32(ITEM_SUBCLASS_TRADE_GOODS_OTHER)) == category)
            requested.emplace(itemId, amount);

    return Withdraw(player, requested);
}

void ReagentBankMgr::AppendChange(CharacterDatabaseTransaction trans, uint32 accountId, uint32 itemId, uint32 amount)
{
    if (amount)
        trans->PAppend("REPLACE INTO account_reagent_bank (account, item, amount) VALUES ({}, {}, {})", accountId, itemId, amount);
    else
        trans->PAppend("DELETE FROM account_reagent_bank WHERE account = {} AND item = {}", accountId, itemId);
}

void ReagentBankMgr::Commit(Player* player, Amounts const& bank, Amounts const& changed)
{
    if (changed.empty())
        return;

    uint32 const accountId = player->GetSession()->GetAccountId();
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    for (auto const& [itemId, change] : changed)
    {
        auto stored = bank.find(itemId);
        AppendChange(trans, accountId, itemId, stored != bank.end() ? stored->second : 0);
    }

    player->SaveInventoryAndGoldToDB(trans);
    CharacterDatabase.CommitTransaction(trans);
}
