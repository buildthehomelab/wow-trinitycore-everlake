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

#include "OutdoorPvPEP.h"
#include "Creature.h"
#include "CreatureGroups.h"
#include "GameObject.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "WorldStatePackets.h"
#include <algorithm>
#include <cmath>
#include <shared_mutex>
#include <utility>
#include <vector>

// World states are the ones the client's AreaPOI icons of the four towers show (AreaPOI 1749-1777). The event ids come from the
// banners' gameobject_template data and are matched to a handler by OutdoorPvP::ProcessEvent.
std::array<EPTowerInfo, EP_TOWER_COUNT> const EPTowers =
{{
    // Northpass: the shrine of Lordaeron's Blessing
    { 181899, { 3181.08f, -4379.36f, 174.123f }, { 2352, 2372, 2373, 2364, 2365, 2362, 2363 }, 13630, 13635, 17696, 139001, 139002 },
    // Crown Guard: the graveyard, opened by the conditions on its graveyard_zone row
    { 182096, { 1860.85f, -3731.23f, 196.716f }, { 2355, 2378, 2379, 2376, 2377, 2374, 2375 }, 13632, 13633, 17689, 0, 0 },
    // Eastwall: the patrol
    { 182097, { 2574.51f, -4794.89f, 144.704f }, { 2361, 2354, 2356, 2357, 2358, 2359, 2360 }, 13631, 13636, 17690, 139003, 139004 },
    // Plaguewood: the flight master, the same spawn for both sides
    { 182098, { 2962.71f, -3042.31f, 154.789f }, { 2353, 2370, 2371, 2368, 2369, 2366, 2367 }, 13629, 13634, 17698, 139005, 139005 }
}};

// Echoes of Lordaeron by towers held
constexpr std::array<std::array<uint32, EP_TOWER_COUNT>, PVP_TEAMS_COUNT> EPBuffs =
{{
    { 11413, 11414, 11415, 1386 },      // Alliance
    { 30880, 30683, 30682, 29520 }      // Horde
}};

EPControlZoneHandler::EPControlZoneHandler(OutdoorPvPEP* pvp, OutdoorPvPEPTower tower) : OutdoorPvPControlZoneHandler(pvp), _pvp(pvp), _tower(tower) { }

void EPControlZoneHandler::HandleProgressEventAlliance(GameObject* controlZone)
{
    _pvp->SetTowerState(_tower, EP_STATE_PROGRESS_A, controlZone);
}

void EPControlZoneHandler::HandleProgressEventHorde(GameObject* controlZone)
{
    _pvp->SetTowerState(_tower, EP_STATE_PROGRESS_H, controlZone);
}

void EPControlZoneHandler::HandleCaptureEventAlliance(GameObject* controlZone)
{
    _pvp->SetTowerState(_tower, EP_STATE_A, controlZone);
}

void EPControlZoneHandler::HandleCaptureEventHorde(GameObject* controlZone)
{
    _pvp->SetTowerState(_tower, EP_STATE_H, controlZone);
}

// contested events are named after the attacker, the state after the holder
void EPControlZoneHandler::HandleContestedEventAlliance(GameObject* controlZone)
{
    if (_pvp->GetOwner(_tower) == TEAM_HORDE)
        _pvp->SetTowerState(_tower, EP_STATE_CONTESTED_H, controlZone);
}

void EPControlZoneHandler::HandleContestedEventHorde(GameObject* controlZone)
{
    if (_pvp->GetOwner(_tower) == TEAM_ALLIANCE)
        _pvp->SetTowerState(_tower, EP_STATE_CONTESTED_A, controlZone);
}

void EPControlZoneHandler::HandleNeutralEvent(GameObject* controlZone)
{
    _pvp->SetTowerState(_tower, EP_STATE_NEUTRAL, controlZone);
}

OutdoorPvPEP::OutdoorPvPEP(Map* map) : OutdoorPvP(map), _towersHeld()
{
    m_TypeId = OUTDOOR_PVP_EP;
}

bool OutdoorPvPEP::SetupOutdoorPvP()
{
    // Stratholme and Scholomance are on maps of their own: Update sees to the buff there
    RegisterZone(EP_ZONE);

    for (uint8 tower = 0; tower < EP_TOWER_COUNT; ++tower)
    {
        ControlZoneHandlers[EPTowers[tower].BannerEntry] = std::make_unique<EPControlZoneHandler>(this, OutdoorPvPEPTower(tower));

        for (uint8 state = 0; state < EP_STATE_COUNT; ++state)
            SetWorldState(EPTowers[tower].WorldStates[state], state == EP_STATE_NEUTRAL ? 1 : 0);
    }

    UpdateTowerCounts();
    return true;
}

// Runs on the world thread while no map updates, so the players of the two dungeons can be touched too
void OutdoorPvPEP::Update(uint32 diff)
{
    OutdoorPvP::Update(diff);

    std::vector<Player*> players;
    {
        std::shared_lock<std::shared_mutex> lock(*HashMapHolder<Player>::GetLock());
        for (auto const& [guid, player] : ObjectAccessor::GetPlayers())
            if (player->IsInWorld() && !player->IsBeingTeleported())
                players.push_back(player);
    }

    for (Player* player : players)
        SyncBuff(player);
}

void OutdoorPvPEP::SendRemoveWorldStates(Player* player)
{
    WorldPackets::WorldState::InitWorldStates initWorldStates;
    initWorldStates.MapID = player->GetMapId();
    initWorldStates.AreaID = player->GetZoneId();
    initWorldStates.SubareaID = player->GetAreaId();
    initWorldStates.Worldstates.emplace_back(EP_WS_TOWER_COUNT_A, 0);
    initWorldStates.Worldstates.emplace_back(EP_WS_TOWER_COUNT_H, 0);

    for (EPTowerInfo const& tower : EPTowers)
        for (int32 worldState : tower.WorldStates)
            initWorldStates.Worldstates.emplace_back(worldState, 0);

    player->SendDirectMessage(initWorldStates.Write());
}

void OutdoorPvPEP::OnCreatureCreate(Creature* creature)
{
    if (creature->GetEntry() == EP_NPC_WILLIAM_KIELAR)
        ApplyOwnerToFlightMaster(creature);
}

void OutdoorPvPEP::OnGameObjectCreate(GameObject* go)
{
    Optional<OutdoorPvPEPTower> tower = GetTowerByBanner(go->GetEntry());
    if (tower)
    {
        // the bar of a banner starts anew whenever its grid loads
        if (Optional<float> value = std::exchange(_towers[*tower].SavedValue, {}))
        {
            // the bar is set in whole points: round so that the tower stays on its side of the neutral band
            TeamId owner = _towers[*tower].Owner;
            // a contested bar must be able to reach its end again
            if (_towers[*tower].State == EP_STATE_CONTESTED_A || _towers[*tower].State == EP_STATE_CONTESTED_H)
                value = std::clamp(*value, 1.0f, 99.0f);
            bool const roundUp = owner == TEAM_ALLIANCE || (owner == TEAM_NEUTRAL && *value < 50.0f);
            go->HandleCustomTypeCommand(GameObjectType::SetControlZoneValue(uint32(roundUp ? std::ceil(*value) : std::floor(*value))));
        }
    }
    else if (go->GetEntry() == EP_GO_TOWER_BANNER)
        tower = GetNearestTower(go->GetPosition());

    if (!tower)
        return;

    _towers[*tower].Banners.insert(go->GetGUID());
    go->SetGoArtKit(GetBannerArtKit(_towers[*tower].Owner));
}

void OutdoorPvPEP::OnGameObjectRemove(GameObject* go)
{
    if (Optional<OutdoorPvPEPTower> tower = GetTowerByBanner(go->GetEntry()))
        _towers[*tower].SavedValue = go->GetControlZoneValue();

    for (TowerStatus& status : _towers)
        status.Banners.erase(go->GetGUID());
}

void OutdoorPvPEP::SetTowerState(OutdoorPvPEPTower tower, OutdoorPvPEPTowerState state, GameObject* controlZone)
{
    TowerStatus& status = _towers[tower];

    TeamId owner;
    switch (state)
    {
        case EP_STATE_A:
        case EP_STATE_PROGRESS_A:
        case EP_STATE_CONTESTED_A:
            owner = TEAM_ALLIANCE;
            break;
        case EP_STATE_H:
        case EP_STATE_PROGRESS_H:
        case EP_STATE_CONTESTED_H:
            owner = TEAM_HORDE;
            break;
        default:
            owner = TEAM_NEUTRAL;
            break;
    }

    if (status.State != state)
    {
        SetWorldState(EPTowers[tower].WorldStates[status.State], 0);
        status.State = state;
        SetWorldState(EPTowers[tower].WorldStates[state], 1);
    }

    if (status.Owner != owner)
        SetOwner(tower, owner, controlZone);
}

void OutdoorPvPEP::SetOwner(OutdoorPvPEPTower tower, TeamId owner, GameObject* controlZone)
{
    EPTowerInfo const& info = EPTowers[tower];
    TowerStatus& status = _towers[tower];
    TeamId const oldOwner = status.Owner;
    status.Owner = owner;

    for (ObjectGuid const& guid : status.Banners)
        if (GameObject* banner = m_map->GetGameObject(guid))
            banner->SetGoArtKit(GetBannerArtKit(owner));

    auto getSpawnGroup = [&info](TeamId team) { return team == TEAM_ALLIANCE ? info.SpawnGroupAlliance : team == TEAM_HORDE ? info.SpawnGroupHorde : 0; };
    if (uint32 spawnGroup = getSpawnGroup(oldOwner))
        m_map->SpawnGroupDespawn(spawnGroup, true);
    if (uint32 spawnGroup = getSpawnGroup(owner))
        m_map->SpawnGroupSpawn(spawnGroup, true);

    UpdateTowerCounts();

    if (owner == TEAM_NEUTRAL)
        return;

    controlZone->SendCustomAnim(owner == TEAM_ALLIANCE ? 1 : 0);
    SendDefenseMessage(EP_ZONE, owner == TEAM_ALLIANCE ? info.TextTakenAlliance : info.TextTakenHorde);
    if (_towersHeld[owner] == EP_TOWER_COUNT)
        SendDefenseMessage(EP_ZONE, owner == TEAM_ALLIANCE ? EP_TEXT_ALL_TOWERS_A : EP_TEXT_ALL_TOWERS_H);

    // Establishing New Outposts / Bolstering Our Defenses
    if (GuidUnorderedSet const* insidePlayers = controlZone->GetInsidePlayers())
        for (ObjectGuid const& guid : *insidePlayers)
            if (Player* player = ObjectAccessor::GetPlayer(*controlZone, guid))
                if (player->GetTeamId() == owner && player->IsOutdoorPvPActive())
                    player->KilledMonsterCredit(info.QuestCredit);
}

void OutdoorPvPEP::UpdateTowerCounts()
{
    _towersHeld.fill(0);
    for (TowerStatus const& status : _towers)
        if (status.Owner != TEAM_NEUTRAL)
            ++_towersHeld[status.Owner];

    SetWorldState(EP_WS_TOWER_COUNT_A, _towersHeld[TEAM_ALLIANCE]);
    SetWorldState(EP_WS_TOWER_COUNT_H, _towersHeld[TEAM_HORDE]);
}

void OutdoorPvPEP::ApplyOwnerToFlightMaster(Creature* creature) const
{
    TeamId const owner = GetOwner(EP_TOWER_PLAGUEWOOD);
    if (owner == TEAM_NEUTRAL)
        return;

    creature->SetFaction(owner == TEAM_ALLIANCE ? EP_FACTION_FLIGHTMASTER_A : EP_FACTION_FLIGHTMASTER_H);
    creature->AddAura(owner == TEAM_ALLIANCE ? EP_SPELL_PARTICLES_BLUE : EP_SPELL_PARTICLES_RED, creature);
}

void OutdoorPvPEP::SyncBuff(Player* player) const
{
    uint32 wanted = 0;
    switch (player->GetZoneId())
    {
        case EP_ZONE:
        case EP_ZONE_STRATHOLME:
        case EP_ZONE_SCHOLOMANCE:
            if (uint8 held = player->GetTeamId() < PVP_TEAMS_COUNT ? _towersHeld[player->GetTeamId()] : 0)
                wanted = EPBuffs[player->GetTeamId()][held - 1];
            break;
        default:
            break;
    }

    for (std::array<uint32, EP_TOWER_COUNT> const& buffs : EPBuffs)
        for (uint32 buff : buffs)
            if (buff != wanted && player->HasAura(buff))
                player->RemoveAurasDueToSpell(buff);

    if (wanted && player->IsAlive() && !player->HasAura(wanted))
        player->CastSpell(player, wanted, true);
}

Optional<OutdoorPvPEPTower> OutdoorPvPEP::GetTowerByBanner(uint32 entry)
{
    for (uint8 tower = 0; tower < EP_TOWER_COUNT; ++tower)
        if (EPTowers[tower].BannerEntry == entry)
            return OutdoorPvPEPTower(tower);

    return {};
}

Optional<OutdoorPvPEPTower> OutdoorPvPEP::GetNearestTower(Position const& pos)
{
    for (uint8 tower = 0; tower < EP_TOWER_COUNT; ++tower)
        if (EPTowers[tower].Pos.IsInDist2d(&pos, 80.0f))
            return OutdoorPvPEPTower(tower);

    return {};
}

uint32 OutdoorPvPEP::GetBannerArtKit(TeamId owner)
{
    switch (owner)
    {
        case TEAM_ALLIANCE:
            return 2;
        case TEAM_HORDE:
            return 1;
        default:
            return 21;
    }
}

class OutdoorPvP_eastern_plaguelands : public OutdoorPvPScript
{
    public:
        OutdoorPvP_eastern_plaguelands() : OutdoorPvPScript("outdoorpvp_ep") { }

        OutdoorPvP* GetOutdoorPvP(Map* map) const override
        {
            return new OutdoorPvPEP(map);
        }
};

// 17635 - Lordaeron Commander, 17647 - Lordaeron Soldier
// 17995 - Lordaeron Veteran, 17996 - Lordaeron Fighter
// The Eastwall patrol: the leader takes its soldiers to the Northpass Tower, where they dismount and stay. A soldier that respawns
// waits at Eastwall for its leader.
struct npc_ep_eastwall_patrol : public ScriptedAI
{
    static constexpr uint32 NPC_COMMANDER = 17635;
    static constexpr uint32 NPC_SOLDIER = 17647;
    static constexpr uint32 NPC_VETERAN = 17995;
    static constexpr uint32 NPC_FIGHTER = 17996;
    static constexpr uint32 MOUNT_ALLIANCE = 2410;
    static constexpr uint32 MOUNT_HORDE = 10671;
    static constexpr uint32 PATH_NORTHPASS = 821763500;
    static constexpr uint32 NODE_LAST = 38;
    static constexpr float WANDER_DISTANCE = 5.0f;

    npc_ep_eastwall_patrol(Creature* creature) : ScriptedAI(creature), _arrived(false) { }

    void JustAppeared() override
    {
        ScriptedAI::JustAppeared();
        me->setActive(true);        // the route crosses grids nobody may have loaded
        MountUp();
        if (IsLeader())
            _scheduler.Schedule(2s, [this](TaskContext const& /*task*/) { Talk(0); });
    }

    void JustReachedHome() override
    {
        ScriptedAI::JustReachedHome();
        if (!_arrived)
            MountUp();
    }

    void WaypointReached(uint32 nodeId, uint32 pathId) override
    {
        if (pathId != PATH_NORTHPASS || nodeId != NODE_LAST || _arrived)
            return;

        // not from inside the waypoint generator's own update
        _scheduler.Schedule(1ms, [this](TaskContext const& /*task*/)
        {
            std::vector<Creature*> members;
            GetCreatureListWithEntryInGrid(members, me, me->GetEntry() == NPC_COMMANDER ? NPC_SOLDIER : NPC_FIGHTER, 100.0f);
            for (Creature* member : members)
                if (member->IsAlive() && member->GetFormation() && member->GetFormation() == me->GetFormation())
                    if (npc_ep_eastwall_patrol* ai = CAST_AI(npc_ep_eastwall_patrol, member->AI()))
                        ai->Arrive();

            Arrive();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        ScriptedAI::UpdateAI(diff);
    }

private:
    bool IsLeader() const { return me->GetEntry() == NPC_COMMANDER || me->GetEntry() == NPC_VETERAN; }

    void MountUp()
    {
        me->Mount(me->GetEntry() == NPC_COMMANDER || me->GetEntry() == NPC_SOLDIER ? MOUNT_ALLIANCE : MOUNT_HORDE);
    }

    void Arrive()
    {
        if (_arrived)
            return;

        _arrived = true;
        if (CreatureGroup* group = me->GetFormation())
            sFormationMgr->RemoveCreatureFromGroup(group, me);

        me->Dismount();
        me->SetHomePosition(me->GetPosition());
        me->SetWanderDistance(WANDER_DISTANCE);
        me->SetDefaultMovementType(RANDOM_MOTION_TYPE);
        if (!me->IsInCombat())
            me->GetMotionMaster()->Initialize();
        me->setActive(false);
    }

    TaskScheduler _scheduler;
    bool _arrived;
};

void AddSC_outdoorpvp_ep()
{
    new OutdoorPvP_eastern_plaguelands();
    RegisterCreatureAI(npc_ep_eastwall_patrol);
}
