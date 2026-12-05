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

// Pet looting (PetLoot.* in worldserver.conf): a player's pet runs to the corpses of the player's kills and loots them, with
// area loot (Loot.EnableAELoot) every corpse around the one it runs to. The looter is the hunter pet or warlock demon when one is
// out (it waits for the fight to end, never leaves a Stay spot and drops the run when it is attacked), else the vanity companion.
// The Everlake addon's settings page turns it on and off for the account with addon messages the player sends itself: "GET",
// "ON" or "OFF", answered with "STATE ON", "STATE OFF" or "STATE DISABLED" (PetLoot.Enable = 0).

#include "ScriptMgr.h"
#include "CellImpl.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "GridNotifiersImpl.h"
#include "GameTime.h"
#include "Item.h"
#include "Loot.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "PetDefines.h"
#include "CharmInfo.h"
#include "Player.h"
#include "SpellMgr.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "World.h"
#include "WorldSession.h"
#include <algorithm>
#include <mutex>
#include <string_view>
#include <unordered_map>

namespace
{
constexpr std::string_view AddonPrefix = "EL_PETLOOT";

constexpr Milliseconds StartDelay = 500ms;      // after the kill: the loot is ready, and an AoE pull's other corpses are down too
constexpr Milliseconds RunCheckInterval = 250ms;
constexpr uint32 RunChecks = 16;                // a companion that cannot get there loots anyway after this many
constexpr uint32 CombatWaitChecks = 40;         // a combat pet waits up to 10 s for the fight to end before it sets out
constexpr float ArriveDistance = 4.0f;

struct
{
    bool Enabled = true;
    bool DefaultOn = true;
    float Radius = 50.0f;
} PetLootConfig;

// Players online with a real client. Kills happen on map threads, so this has a lock.
struct PlayerState
{
    bool On = true;
    bool Chosen = false;                        // set from the settings this session, so the login load is older
    TimePoint BusyUntil = TimePoint::min();     // a looting run is under way; a deadline, so a run dropped with its event lapses
};

std::mutex StatesLock;
std::unordered_map<ObjectGuid, PlayerState> States;

bool IsOn(Player const* player)
{
    std::scoped_lock lock(StatesLock);
    auto itr = States.find(player->GetGUID());
    return itr != States.end() && itr->second.On;
}

Creature* GetCompanion(Player const* player)
{
    return player->GetCritterGUID().IsEmpty() ? nullptr : ObjectAccessor::GetCreature(*player, player->GetCritterGUID());
}

// The hunter pet or warlock demon, when it may leave its owner's side: not told to stay, not possessed (Eyes of the Beast)
Pet* GetCombatPet(Player const* player)
{
    Pet* pet = player->GetPet();
    if (!pet || !pet->IsAlive() || pet->isPossessed() || !pet->GetCharmInfo() || pet->GetCharmInfo()->HasStayCommand())
        return nullptr;

    return pet;
}

// Who runs to the corpses: the combat pet first, else the companion
Creature* GetLooter(Player const* player)
{
    if (Pet* pet = GetCombatPet(player))
        return pet;

    return GetCompanion(player);
}

bool HasLooter(Player const* player)
{
    return !player->GetCritterGUID().IsEmpty() || !player->GetPetGUID().IsEmpty();
}

// A combat pet is busy while it or its owner fights
bool IsFighting(Player const* player, Creature const* pet)
{
    return pet->IsPet() && (pet->GetVictim() || pet->IsInCombat() || player->IsInCombat());
}

// An item the loot window would let the player take now: not rolling, another player's or for the master looter
bool IsTakeable(Player const* player, Loot const& loot, LootItem const& item)
{
    Optional<LootSlotType> uiType = item.GetUiTypeForPlayer(player, loot);
    if (uiType != LOOT_SLOT_TYPE_ALLOW_LOOT && uiType != LOOT_SLOT_TYPE_OWNER)
        return false;

    if (item.is_blocked)
        return false;

    switch (item.type)
    {
        case LootItemType::Item:
        {
            ItemPosCountVec dest;
            return player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, item.itemid, item.count) == EQUIP_ERR_OK;
        }
        case LootItemType::Currency:
            return true;
        default:
            return false;                       // tracking quests are done by opening the loot
    }
}

Loot* GetCorpseLoot(Player const* player, Creature const* corpse)
{
    if (corpse->IsAlive() || !corpse->HasDynamicFlag(UNIT_DYNFLAG_LOOTABLE) || !player->isAllowedToLoot(corpse))
        return nullptr;

    // not skinning loot, nor what was pickpocketed
    Loot* loot = corpse->GetLootForPlayer(player);
    return loot && loot->loot_type == LOOT_CORPSE ? loot : nullptr;
}

// Something to do at this corpse. One with only items that don't fit the bags or are being rolled for is left alone, or the
// companion would run back to it after every kill.
bool WantsLoot(Player const* player, Creature const* corpse)
{
    Loot const* loot = GetCorpseLoot(player, corpse);
    if (!loot)
        return false;

    if (!loot->WasOpened() || loot->gold)
        return true;

    return std::ranges::any_of(loot->items, [&](LootItem const& item) { return IsTakeable(player, *loot, item); });
}

class WantedCorpseCheck
{
public:
    WantedCorpseCheck(Player const* player, GuidSet const& done) : _player(player), _done(done) { }

    bool operator()(Creature const* creature) const
    {
        return !creature->IsAlive() && _player->IsWithinDist(creature, PetLootConfig.Radius) && !_done.contains(creature->GetGUID())
            && WantsLoot(_player, creature);
    }

private:
    Player const* _player;
    GuidSet const& _done;
};

// What opening the corpse, taking everything and closing it does, without a loot window
void LootCorpse(Player* player, Creature* corpse, AELootResult& result)
{
    Loot* loot = GetCorpseLoot(player, corpse);
    if (!loot)
        return;

    // the player has it open: that window goes on as it is, only emptier
    bool const viewing = player->GetAELootView().contains(loot->GetGUID());

    // starts the group's rolls if nobody opened it yet
    loot->OnLootOpened(player->GetMap(), player);

    if (loot->gold)
        player->GetSession()->TakeLootMoney(loot);

    for (uint32 slot = 0; slot < loot->items.size(); ++slot)
        if (IsTakeable(player, *loot, loot->items[slot]))
            player->StoreLootItem(corpse->GetGUID(), uint8(slot), loot, &result);

    if (!viewing)
        player->GetSession()->DoLootRelease(loot);
}

class PetLootRun : public BasicEvent
{
public:
    explicit PetLootRun(Player* player) : _player(player) { }

    bool Execute(uint64 /*e_time*/, uint32 /*p_time*/) override
    {
        Creature* pet = _player->IsInWorld() && _player->IsAlive() ? GetLooter(_player) : nullptr;
        if (!pet || !pet->IsAlive() || !pet->IsInMap(_player) || !PetLootConfig.Enabled || !IsOn(_player))
        {
            Finish(pet);
            return true;
        }

        // the looter changed (a pet was called or dismissed): the old one goes back to its owner
        if (_looter != pet->GetGUID())
        {
            if (_moved)
                if (Creature* old = ObjectAccessor::GetCreature(*_player, _looter))
                    if (old->IsAlive() && !old->GetVictim())
                        Finish(old);

            _looter = pet->GetGUID();
            _moved = false;
            _target.Clear();
        }

        if (IsFighting(_player, pet))
        {
            // set out only once the fight is over; one that is attacked on the way fights, and its AI takes it from there
            if (!_moved && _combatChecks++ < CombatWaitChecks)
                return Again();

            _moved = false;
            Finish(pet);
            return true;
        }

        if (!_target.IsEmpty())
        {
            Creature* target = ObjectAccessor::GetCreature(*_player, _target);
            if (target && !pet->IsWithinDist(target, ArriveDistance) && _checks++ < RunChecks && WantsLoot(_player, target))
                return Again();

            if (target)
                LootAround(pet, target);

            _done.insert(_target);
            _target.Clear();
        }

        std::vector<Creature*> corpses = FindCorpses();
        if (corpses.empty())
        {
            Finish(pet);
            return true;
        }

        Creature* next = *std::ranges::min_element(corpses, {}, [&](Creature const* corpse) { return pet->GetExactDistSq(corpse); });
        _target = next->GetGUID();
        _checks = 0;
        _moved = true;
        pet->GetMotionMaster()->MovePoint(0, next->GetPosition());
        return Again();
    }

private:
    std::vector<Creature*> FindCorpses() const
    {
        std::vector<Creature*> corpses;
        WantedCorpseCheck check(_player, _done);
        Trinity::CreatureListSearcher searcher(_player, corpses, check);
        Cell::VisitGridObjects(_player, searcher, PetLootConfig.Radius);
        return corpses;
    }

    void LootAround(Creature* pet, Creature* target)
    {
        // whatever happens to the target since it was picked, the other corpses are still to be looted
        std::vector<Creature*> corpses;
        if (sWorld->getBoolConfig(CONFIG_ENABLE_AE_LOOT))
        {
            corpses = FindCorpses();
            std::erase_if(corpses, [target](Creature const* corpse) { return !corpse->IsWithinDist(target, AE_LOOT_DISTANCE); });
        }
        else if (WantedCorpseCheck(_player, _done)(target))
            corpses.push_back(target);

        if (corpses.empty())
            return;

        pet->HandleEmoteCommand(EMOTE_ONESHOT_LOOT);

        // items of several corpses show stacked in chat, as area loot's do
        AELootResult result;
        for (Creature* corpse : corpses)
        {
            LootCorpse(_player, corpse, result);
            _done.insert(corpse->GetGUID());
        }

        for (AELootResult::ResultValue const& value : result)
        {
            _player->SendNewItem(value.item, value.count, false, false, true, value.dungeonEncounterId);
            _player->UpdateCriteria(CriteriaType::LootItem, value.item->GetEntry(), value.count);
            _player->UpdateCriteria(CriteriaType::GetLootByType, value.item->GetEntry(), value.count, value.lootType);
            _player->UpdateCriteria(CriteriaType::LootAnyItem, value.item->GetEntry(), value.count);
        }

        Unit::ProcSkillsAndAuras(_player, nullptr, PROC_FLAG_LOOTED, PROC_FLAG_NONE, PROC_SPELL_TYPE_MASK_ALL, PROC_SPELL_PHASE_NONE,
            PROC_HIT_NONE, nullptr, nullptr, nullptr);
    }

    bool Again()
    {
        {
            std::scoped_lock lock(StatesLock);
            if (auto itr = States.find(_player->GetGUID()); itr != States.end())
                itr->second.BusyUntil = GameTime::Now() + 3s;
        }

        _player->m_Events.AddEventAtOffset(this, RunCheckInterval);
        return false;
    }

    void Finish(Creature* pet)
    {
        {
            std::scoped_lock lock(StatesLock);
            if (auto itr = States.find(_player->GetGUID()); itr != States.end())
                itr->second.BusyUntil = TimePoint::min();
        }

        if (pet && _moved)
        {
            // as PetAI's own return to the owner: following again once it gets there
            if (pet->IsPet() && pet->GetCharmInfo())
            {
                pet->GetCharmInfo()->SetIsFollowing(false);
                pet->GetCharmInfo()->SetIsReturning(true);
            }

            Minion const* minion = pet->HasUnitTypeMask(UNIT_MASK_MINION) ? static_cast<Minion const*>(pet) : nullptr;
            pet->GetMotionMaster()->MoveFollow(_player, PET_FOLLOW_DIST, minion ? minion->GetFollowAngle() : PET_FOLLOW_ANGLE);
        }
    }

    Player* _player;                            // owns the event
    ObjectGuid _looter;
    ObjectGuid _target;
    GuidSet _done;
    uint32 _checks = 0;
    uint32 _combatChecks = 0;
    bool _moved = false;
};

void StartRun(Player* player)
{
    {
        // a run looks for more corpses before it ends, so one at a time is enough
        std::scoped_lock lock(StatesLock);
        auto itr = States.find(player->GetGUID());
        if (itr == States.end() || !itr->second.On || itr->second.BusyUntil > GameTime::Now())
            return;

        itr->second.BusyUntil = GameTime::Now() + 3s;
    }

    player->m_Events.AddEventAtOffset(new PetLootRun(player), StartDelay);
}

void SendState(Player* player)
{
    player->WhisperAddon(!PetLootConfig.Enabled ? "STATE DISABLED" : IsOn(player) ? "STATE ON" : "STATE OFF",
        std::string(AddonPrefix), false, player);
}

void HandleAddonMessage(Player* player, std::string const& prefix, std::string const& text)
{
    if (prefix != AddonPrefix)
        return;

    if (text == "ON" || text == "OFF")
    {
        bool const on = text == "ON";
        bool changed = false;
        {
            std::scoped_lock lock(StatesLock);
            auto itr = States.find(player->GetGUID());
            if (itr == States.end())
                return;

            changed = itr->second.On != on || !itr->second.Chosen;
            itr->second.On = on;
            itr->second.Chosen = true;
        }

        if (changed)
            CharacterDatabase.PExecute("REPLACE INTO account_pet_loot (accountId, enabled) VALUES ({}, {})",
                player->GetSession()->GetAccountId(), on ? 1 : 0);
    }
    else if (text != "GET")
        return;

    SendState(player);
}
}

class classic_pet_loot_world : public WorldScript
{
public:
    classic_pet_loot_world() : WorldScript("classic_pet_loot_world") { }

    void OnConfigLoad(bool /*reload*/) override
    {
        PetLootConfig.Enabled = sConfigMgr->GetBoolDefault("PetLoot.Enable", true);
        PetLootConfig.DefaultOn = sConfigMgr->GetBoolDefault("PetLoot.DefaultOn", true);
        PetLootConfig.Radius = std::clamp(sConfigMgr->GetFloatDefault("PetLoot.Radius", 50.0f), 5.0f, 100.0f);
    }
};

class classic_pet_loot_unit : public UnitScript
{
public:
    classic_pet_loot_unit() : UnitScript("classic_pet_loot_unit") { }

    // Any kill: the player's own, its pet's or a group member's (the loot is made right after this, before the run starts)
    void OnUnitDeath(Unit* victim, Unit* /*killer*/) override
    {
        if (!PetLootConfig.Enabled)
            return;

        Creature const* creature = victim->ToCreature();
        if (!creature || creature->IsPet())
            return;

        for (ObjectGuid const& tapper : creature->GetTapList())
            if (Player* player = ObjectAccessor::GetPlayer(*creature, tapper))
                if (HasLooter(player) && !player->GetSession()->IsBot())
                    StartRun(player);
    }
};

class classic_pet_loot_player : public PlayerScript
{
public:
    classic_pet_loot_player() : PlayerScript("classic_pet_loot_player") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        WorldSession* session = player->GetSession();
        if (session->IsBot())
            return;

        ObjectGuid const guid = player->GetGUID();
        {
            std::scoped_lock lock(StatesLock);
            States[guid] = PlayerState{ .On = PetLootConfig.DefaultOn };
        }

        session->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(Trinity::StringFormat(
            "SELECT enabled FROM account_pet_loot WHERE accountId = {}", session->GetAccountId()).c_str())
            .WithCallback([session, guid](QueryResult result)
            {
                Player* player = session->GetPlayer();
                if (!result || !player || player->GetGUID() != guid)
                    return;

                {
                    std::scoped_lock lock(StatesLock);
                    auto itr = States.find(guid);
                    if (itr == States.end() || itr->second.Chosen)
                        return;

                    itr->second.On = (*result)[0].GetUInt8() != 0;
                }

                // the addon may have asked before this came back
                SendState(player);
            }));
    }

    void OnLogout(Player* player) override
    {
        std::scoped_lock lock(StatesLock);
        States.erase(player->GetGUID());
    }

    void OnAddonMessageSent(Player* player, uint32 /*type*/, std::string const& prefix, std::string const& text, Player* receiver) override
    {
        if (receiver == player)
            HandleAddonMessage(player, prefix, text);
    }

    // a grouped client may send it to its group instead of to itself
    void OnAddonMessageSent(Player* player, uint32 /*type*/, std::string const& prefix, std::string const& text, Group* /*group*/) override
    {
        HandleAddonMessage(player, prefix, text);
    }
};

void AddSC_classic_pet_loot()
{
    new classic_pet_loot_world();
    new classic_pet_loot_unit();
    new classic_pet_loot_player();
}
