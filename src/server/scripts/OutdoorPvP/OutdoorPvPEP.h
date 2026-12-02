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

#ifndef OUTDOOR_PVP_EP_
#define OUTDOOR_PVP_EP_

#include "ObjectGuid.h"
#include "Optional.h"
#include "OutdoorPvP.h"
#include <array>

enum OutdoorPvPEPMisc
{
    EP_ZONE                     = 139,
    EP_ZONE_STRATHOLME          = 2017,
    EP_ZONE_SCHOLOMANCE         = 2057,

    EP_NPC_WILLIAM_KIELAR       = 17209,
    EP_GO_TOWER_BANNER          = 182106,   // the two small banners of every tower

    EP_FACTION_FLIGHTMASTER_A   = 774,
    EP_FACTION_FLIGHTMASTER_H   = 775,
    EP_SPELL_PARTICLES_BLUE     = 17327,
    EP_SPELL_PARTICLES_RED      = 31309,

    EP_TEXT_ALL_TOWERS_H        = 13637,
    EP_TEXT_ALL_TOWERS_A        = 13638,

    EP_WS_TOWER_COUNT_A         = 2327,
    EP_WS_TOWER_COUNT_H         = 2328
};

enum OutdoorPvPEPTower : uint8
{
    EP_TOWER_NORTHPASS,
    EP_TOWER_CROWN_GUARD,
    EP_TOWER_EASTWALL,
    EP_TOWER_PLAGUEWOOD,

    EP_TOWER_COUNT
};

// order of EPTowerInfo::WorldStates
enum OutdoorPvPEPTowerState : uint8
{
    EP_STATE_NEUTRAL,
    EP_STATE_A,
    EP_STATE_H,
    EP_STATE_PROGRESS_A,
    EP_STATE_PROGRESS_H,
    EP_STATE_CONTESTED_A,
    EP_STATE_CONTESTED_H,

    EP_STATE_COUNT
};

struct EPTowerInfo
{
    uint32 BannerEntry;
    Position Pos;
    std::array<int32, EP_STATE_COUNT> WorldStates;
    uint32 TextTakenAlliance;
    uint32 TextTakenHorde;
    uint32 QuestCredit;
    uint32 SpawnGroupAlliance;      // manual spawn groups up while the side holds the tower, 0 = none
    uint32 SpawnGroupHorde;
};

class OutdoorPvPEP;

class EPControlZoneHandler : public OutdoorPvPControlZoneHandler
{
public:
    explicit EPControlZoneHandler(OutdoorPvPEP* pvp, OutdoorPvPEPTower tower);

    void HandleProgressEventAlliance(GameObject* controlZone) override;
    void HandleProgressEventHorde(GameObject* controlZone) override;
    void HandleCaptureEventAlliance(GameObject* controlZone) override;
    void HandleCaptureEventHorde(GameObject* controlZone) override;
    void HandleContestedEventAlliance(GameObject* controlZone) override;
    void HandleContestedEventHorde(GameObject* controlZone) override;
    void HandleNeutralEvent(GameObject* controlZone) override;

private:
    OutdoorPvPEP* _pvp;
    OutdoorPvPEPTower _tower;
};

class OutdoorPvPEP : public OutdoorPvP
{
public:
    explicit OutdoorPvPEP(Map* map);

    bool SetupOutdoorPvP() override;
    void Update(uint32 diff) override;
    void SendRemoveWorldStates(Player* player) override;

    void OnCreatureCreate(Creature* creature) override;
    void OnGameObjectCreate(GameObject* go) override;
    void OnGameObjectRemove(GameObject* go) override;

    // owner of the tower, TEAM_NEUTRAL if neither side holds it
    TeamId GetOwner(OutdoorPvPEPTower tower) const { return _towers[tower].Owner; }

    void SetTowerState(OutdoorPvPEPTower tower, OutdoorPvPEPTowerState state, GameObject* controlZone);

private:
    struct TowerStatus
    {
        OutdoorPvPEPTowerState State = EP_STATE_NEUTRAL;
        TeamId Owner = TEAM_NEUTRAL;
        Optional<float> SavedValue;         // bar of a banner whose grid is not loaded
        GuidUnorderedSet Banners;           // control zone and small banners that are loaded
    };

    void SetOwner(OutdoorPvPEPTower tower, TeamId owner, GameObject* controlZone);
    void UpdateTowerCounts();
    void ApplyOwnerToFlightMaster(Creature* creature) const;
    void SyncBuff(Player* player) const;

    static Optional<OutdoorPvPEPTower> GetTowerByBanner(uint32 entry);
    static Optional<OutdoorPvPEPTower> GetNearestTower(Position const& pos);
    static uint32 GetBannerArtKit(TeamId owner);

    std::array<TowerStatus, EP_TOWER_COUNT> _towers;
    std::array<uint8, PVP_TEAMS_COUNT> _towersHeld;
};

#endif
