// BotGroupBuilder - see header.

#include "BotPool.h"
#include "QueueTactics.h"
#include "BotGroupBuilder.h"

#include "../Services.h"
#include "../Threading/IntentQueue.h"
#include "../Bot/BotIntent.h"
#include "../Bot/BotRegistry.h"
#include "../Bot/BotAI.h"
#include "../Bot/BotArchetype.h"
#include "BotGuildMgr.h"
#include "BotAccountMgr.h"          // companion (non-pool account) exemption
#include "OwnerRegistry.h"          // companion (owner-bound) exemption
#include "WorldBossResponder.h"     // world-boss response: settings and the formed group

#include "DB2Stores.h"
#include "../LfgBotFill.h"
#include "Battleground.h"
#include "BattlegroundMgr.h"
#include "Random.h"
#include "GameTime.h"
#include "Group.h"
#include "GroupMgr.h"
#include "ObjectAccessor.h"
#include "Map.h"
#include "Player.h"
#include "WorldSession.h"
#include "Log.h"

#include "BotPopulationManager.h"   // arena team: log offline pool bots in (DeferLogin / ProtectFromKick)
#include "../Bot/ClassTables.h"     // MaxPlayerLevel, IsTankSpec / IsHealerSpec
#include "../Api/ClassicSpec.h"     // EffectiveSpecId
#include "GroupRolePick.h"
#include "DatabaseEnv.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace Playerbot::V2 {

namespace {

// An arena team for a real party (ArenaTeamForming) found too few free bots: the online world bots of that faction and level
// stand as residents around real players (WorldBusy) or play elsewhere. Log in up to `need` offline pool bots of the faction
// and level band, as the battleground filler's reuse pass does, so the next ask (Module::RecheckArenaWaits, every 30 s) finds
// them free. No queue tag is set: the team is formed and queued by BotGroupBuilder, not by the solo queue pipeline.
// A bot asked for in the last 3 minutes is not asked for again while its login is under way.
uint32 LoginOfflineArenaBots(uint32 faction_mask, uint8 level_min, uint8 level_max, uint32 need)
{
    static std::unordered_map<uint64, uint32> recently;   // guid -> getMSTime() of the login request (world thread only)
    uint32 const now = getMSTime();
    std::erase_if(recently, [now](auto const& kv) { return getMSTimeDiff(kv.second, now) > 3u * 60u * 1000u; });

    QueryResult res = CharacterDatabase.PQuery(
        "SELECT c.guid, c.race FROM characters c "
        "JOIN playerbot_v2_character pv ON pv.character_guid_low = c.guid "
        "JOIN playerbot_v2_account pa ON pa.account_id = c.account "
        "WHERE c.online = 0 AND c.totaltime > 0 AND pv.owner_account_id = 0 "
        "AND (pv.jit_for_queue IS NULL OR pv.jit_for_queue = '') "
        "AND c.level BETWEEN {} AND {} ORDER BY RAND() LIMIT 200",
        uint32(level_min ? level_min : 1), uint32(level_max ? level_max : ::Playerbot::MaxPlayerLevel()));
    if (!res)
        return 0;

    uint32 asked = 0;
    do
    {
        Field const* f = res->Fetch();
        uint64 const guid = f[0].GetUInt64();
        uint8 const race = f[1].GetUInt8();
        uint32 const bit = Player::TeamForRace(race) == ALLIANCE ? 0x1u : 0x2u;
        if (faction_mask != 0 && (faction_mask & bit) == 0)
            continue;
        if (::Playerbot::Pool::IsScenarioBot(guid) || recently.contains(guid))
            continue;
        recently[guid] = now;
        Services::Population().DeferLogin(guid);
        Services::Population().ProtectFromKick(guid, 10u * 60u * 1000u);
        ++asked;
    } while (asked < need && res->NextRow());
    return asked;
}

// Pull a bot's faction-team (Alliance/Horde) from its Player* via TC's
// race table. Returns 0 = Alliance, 1 = Horde, or 0xFF when unknown
// (caller should skip).
uint8 BotFactionIndex(Player const* p)
{
    if (!p) return 0xFF;
    return (Player::TeamForRace(p->GetRace()) == ALLIANCE) ? 0u : 1u;
}

// Compose the faction-mask bit for index 0=Alliance / 1=Horde.
uint32 FactionMaskBit(uint8 idx)
{
    return idx <= 1 ? (1u << idx) : 0u;
}

} // anonymous

void BotGroupBuilder::RegisterSubscriptions(BotCoordinationBus& bus)
{
    // Heavy work (registry walk + invite cascade) → async dispatch.
    // The bus drains on world-thread Tick so we still execute on the
    // world thread, just decoupled from the publisher's tick.
    bus.Subscribe(CoordSignal::GuildEventForming,
        [this](CoordEvent const& ev) { OnGuildEventForming(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::LfgTankNeeded,
        [this](CoordEvent const& ev) { OnLfgRoleNeeded(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::LfgHealerNeeded,
        [this](CoordEvent const& ev) { OnLfgRoleNeeded(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::LfgDpsNeeded,
        [this](CoordEvent const& ev) { OnLfgRoleNeeded(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::BgTeamForming,
        [this](CoordEvent const& ev) { OnBgTeamForming(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::ArenaTeamForming,
        [this](CoordEvent const& ev) { OnArenaTeamForming(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::OwnerSquadAssemble,
        [this](CoordEvent const& ev) { OnOwnerSquadAssemble(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::WorldBossSpotted,
        [this](CoordEvent const& ev) { OnWorldBossSpotted(ev); },
        CoordDispatch::Async);
    bus.Subscribe(CoordSignal::MPlusKeyForming,
        [this](CoordEvent const& ev) { OnMPlusKeyForming(ev); },
        CoordDispatch::Async);
}

std::vector<uint64> BotGroupBuilder::PickCandidates(GroupRequest const& req)
{
    // Walk all in-world online bots via the registry. Filter by:
    //   - Online + alive + not in a group
    //   - Faction mask
    //   - Level bracket
    //   - Optional guild_id match
    // Sort by leader-affinity then by activity (longest in-world first)
    // so the same recurring set tends to anchor groups.
    std::vector<uint64> picked;
    picked.reserve(req.required);

    if (!Services::Initialized()) return picked;
    BotRegistry& reg = Services::Registry();

    // Pass 1: leader candidate if explicitly requested.
    if (req.leader_low != 0)
    {
        if (Player* lp = ObjectAccessor::FindConnectedPlayer(
                ObjectGuid::Create<HighGuid::Player>(req.leader_low)))
        {
            if (lp->IsInWorld() && lp->IsAlive() && !lp->GetGroup() &&
                !lp->IsInCombat() && !lp->IsDeserter() &&
                !lp->InBattleground() && !lp->InBattlegroundQueue(/*ignoreArena*/ false))
                picked.push_back(req.leader_low);
        }
    }

    // Pass 2: walk the registry of registered bots, collect all eligible
    // candidates into a pool. We DON'T cap here — role balancing (below)
    // needs the full eligible set so it can prefer tank/healer-affinity
    // bots for the requested role slots instead of taking whatever the
    // registry iteration order yields first (which was all-DPS in practice).
    std::vector<uint64> pool;
    std::vector<float> pool_dist;   // world boss: distance to the boss, to draft the nearest first
    pool.reserve(req.required * 4);
    // why bots of the right faction and level were not taken (logged for an arena team that cannot be made)
    struct { uint32 fits = 0, not_free = 0, deserter = 0, in_bg = 0, in_dungeon = 0, owned = 0; } why;
    reg.for_each([&](BotId id, BotRegistryEntry const& /*entry*/) {
        if (id == req.leader_low) return;
        Player* p = ObjectAccessor::FindConnectedPlayer(
            ObjectGuid::Create<HighGuid::Player>(id));
        if (!p) return;

        // Faction filter.
        if (req.faction_mask != 0)
        {
            const uint8 fi = BotFactionIndex(p);
            if ((req.faction_mask & FactionMaskBit(fi)) == 0) return;
        }
        // Level filter.
        const uint8 lvl = p->GetLevel();
        if (req.level_min != 0 && lvl < req.level_min) return;
        if (req.level_max != 0 && lvl > req.level_max) return;
        // Guild filter.
        if (req.guild_id != 0 && p->GetGuildId() != req.guild_id) return;
        ++why.fits;

        // The shared eligibility rule (BotPool.h): never a companion, a real player's alt, a bot in an instance, or a
        // resident the world spawner holds for a player. The world-boss draft may take a placed resident (it holds it as reserved
        // and hands it back); never one reserved for another boss.
        ::Playerbot::Pool::FreeFacts const facts = ::Playerbot::Pool::FreeFactsOf(p, id);
        ::Playerbot::Pool::Verdict const verdict = req.world_boss ? ::Playerbot::Pool::CheckDraftableForWorldBoss(facts)
                                                                 : ::Playerbot::Pool::CheckFree(facts);
        if (verdict != ::Playerbot::Pool::Verdict::Free) { ++why.not_free; return; }
        float dist = 0.f;
        if (req.world_boss && req.near_radius > 0.f)
        {
            WorldBoss::Candidate c;
            c.level = p->GetLevel();
            c.faction = FactionMaskBit(BotFactionIndex(p));
            c.map = p->GetMapId();
            c.dist = dist = std::hypot(p->GetPositionX() - req.near_x, p->GetPositionY() - req.near_y);
            if (!WorldBoss::Draftable(c, req.level_min, req.faction_mask, req.near_map, req.near_radius)) return;
        }

        // Availability filters: never pull a bot that's mid-fight, sitting
        // under a Deserter debuff, or already parked in a BG/arena queue
        // into a fresh group. These were previously enforced only at the
        // final api.bg_queue gate; doing it here too keeps the formed group
        // from including members that the leader's queue would then reject
        // (which, for arenas, fails the whole group's CanJoinBattlegroundQueue).
        if (p->IsDeserter()) { ++why.deserter; return; }
        if (p->InBattleground() || p->InBattlegroundQueue(/*ignoreArena*/ false)) { ++why.in_bg; return; }

        // Same exemptions as the queue filler: a player's own companion or alt, and a bot inside a dungeon or raid, are not
        // drafted into a premade (audit B 1.2).
        if (p->GetMap() && p->GetMap()->IsDungeon()) { ++why.in_dungeon; return; }
        if (Services::Owners().GetOwner(id).account_id != 0) { ++why.owned; return; }
        if (WorldSession const* bsess = p->GetSession())
            if (!Services::Accounts().is_pool_account(bsess->GetAccountId())) { ++why.owned; return; }

        pool.push_back(id);
        pool_dist.push_back(dist);
    });
    if (req.source == CoordSignal::ArenaTeamForming && pool.size() < req.required)
        TC_LOG_INFO("playerbot.v2", "[arena] bots of the faction and level: {}; taken elsewhere: {} not free (world spawner, "
            "instance), {} deserter, {} in a battleground or its queue, {} in a dungeon, {} owned; free: {}",
            why.fits, why.not_free, why.deserter, why.in_bg, why.in_dungeon, why.owned, pool.size());

    // World boss: nearest first, so the role pick below (Fleet::PickGroupRoles, stable) prefers near bots among equals and the backfill takes the
    // nearest of the rest. Fewer than the minimum: no group at all.
    if (req.world_boss)
    {
        std::vector<size_t> order(pool.size());
        for (size_t i = 0; i < order.size(); ++i) order[i] = i;
        std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return pool_dist[a] < pool_dist[b]; });
        std::vector<uint64> sorted;
        sorted.reserve(pool.size());
        for (size_t i : order) sorted.push_back(pool[i]);
        pool.swap(sorted);
        if (picked.size() + pool.size() < req.min_required)
            return {};
    }

    // Role balancing: when the request names role places, the tank and healer places go to the bots whose spec plays the role,
    // then to the classes that can (Fleet/GroupRolePick.h); the damage places prefer damage specs; the rest backfills in registry
    // order. The archetype role_affinity this used to sort by is {0.10, 0.10, 0.80} for every archetype, so the tank and healer
    // passes took nobody and the group was the first free bots. No role mix requested: plain registry order, as before.
    const bool role_balanced =
        req.want_tank != 0 || req.want_healer != 0 || req.want_dps != 0;
    if (!role_balanced)
    {
        for (uint64 id : pool)
        {
            if (picked.size() >= req.required) break;
            picked.push_back(id);
        }
        return picked;
    }

    std::vector<Fleet::GroupRoleCandidate> roles;
    roles.reserve(pool.size());
    for (uint64 id : pool)
    {
        Fleet::GroupRoleCandidate c;
        if (Player const* p = ObjectAccessor::FindConnectedPlayer(ObjectGuid::Create<HighGuid::Player>(id)))
        {
            c.cls = p->GetClass();
            uint16 const spec = uint16(::Playerbot::Classic::EffectiveSpecId(p));
            c.specRole = IsTankSpec(c.cls, spec) ? Fleet::kGroupTank : IsHealerSpec(c.cls, spec) ? Fleet::kGroupHealer : Fleet::kGroupDps;
        }
        roles.push_back(c);
    }
    size_t const room = req.required > picked.size() ? req.required - picked.size() : 0;
    uint32 spec_tanks = 0, spec_healers = 0;
    for (size_t idx : Fleet::PickGroupRoles(roles, req.want_tank, req.want_healer, req.want_dps, room))
    {
        picked.push_back(pool[idx]);
        spec_tanks += roles[idx].specRole == Fleet::kGroupTank ? 1u : 0u;
        spec_healers += roles[idx].specRole == Fleet::kGroupHealer ? 1u : 0u;
    }
    TC_LOG_DEBUG("playerbot.v2", "[BotGroupBuilder] role pick (source {}): wants {} tank / {} healer / {} dps of {} free; took {} ({} tank spec, {} healer spec)",
                 uint32(req.source), uint32(req.want_tank), uint32(req.want_healer), uint32(req.want_dps), pool.size(), picked.size(), spec_tanks, spec_healers);

    return picked;
}

uint32 BotGroupBuilder::BuildGroup(GroupRequest const& req, uint64* leader_out)
{
    std::vector<uint64> cands = PickCandidates(req);
    // An arena team must be the full size: a short one would only wait in the queue (api.bg_queue refuses it anyway).
    if (req.source == CoordSignal::ArenaTeamForming && cands.size() < req.required)
    {
        uint32 const missing = uint32(req.required - cands.size());
        uint32 const logging_in = LoginOfflineArenaBots(req.faction_mask, req.level_min, req.level_max, missing);
        TC_LOG_INFO("playerbot.v2", "[arena] no bot team yet: {} free bot(s) of {} needed (faction mask {}, level {}-{}); "
            "{} offline bot(s) logging in for the next try",
            cands.size(), uint32(req.required), req.faction_mask, uint32(req.level_min), uint32(req.level_max), logging_in);
        return 0;
    }
    if (cands.size() < std::max<size_t>(2, req.min_required))   // can't form a group of one (nor one under the asked minimum)
        return 0;

    // Cap to required size.
    if (cands.size() > req.required) cands.resize(req.required);

    // Form the group DIRECTLY (server-side Group::Create + AddMember) rather
    // than invite->accept (2026-06-23). Bot invitees rarely run the accept rule
    // in time — busy leveling/questing bots left every premade stuck at size 1,
    // so DrainPending aged them out and NOTHING queued (broke arena skirmishes
    // AND guild BG/dungeon-night premades alike: idle:group_invite_accept fired
    // 0 times live). Direct membership is the exact commit the core performs on
    // invite-accept (GroupHandler.cpp: new Group -> Create(leader) ->
    // sGroupMgr->AddGroup -> AddMember) and needs no invitee consent. Runs on
    // the world thread (bus DrainAsync), so Group/ObjectAccessor ops are safe.
    const uint64 leader_low = cands.front();
    Player* leader = ObjectAccessor::FindConnectedPlayer(
        ObjectGuid::Create<HighGuid::Player>(leader_low));
    if (!leader || leader->GetGroup())
    {
        TC_LOG_INFO("playerbot.v2",
            "[BotGroupBuilder] BuildGroup abort: leader_low={} offline-or-grouped",
            leader_low);
        return 0;
    }
    Group* g = new Group();
    if (!g->Create(leader)) { delete g; return 0; }
    sGroupMgr->AddGroup(g);
    // Party caps at 5; a larger premade (raid night) must be a raid group.
    if (req.required > 5)
        g->ConvertToRaid();
    uint32 added = 0;
    for (size_t i = 1; i < cands.size(); ++i)
    {
        Player* m = ObjectAccessor::FindConnectedPlayer(
            ObjectGuid::Create<HighGuid::Player>(cands[i]));
        if (!m || m->GetGroup() || m->GetTeam() != leader->GetTeam()) continue;
        if (g->IsFull()) break;
        if (g->AddMember(m)) ++added;
    }

    TC_LOG_INFO("playerbot.v2",
        "[BotGroupBuilder] Formed group: leader_low={} added={} size={} src=signal {} content_id={}",
        leader_low, added, g->GetMembersCount(), static_cast<uint32>(req.source), req.content_id);

    if (added > 0 && leader_out)
        *leader_out = leader_low;

    // D.4: stamp a pending-finish record so the next DrainPending pass
    // (10s later) fires the content-specific queue / walk.
    if (added > 0)
    {
        PendingFinish pf{};
        pf.leader_low = leader_low;
        pf.source     = req.source;
        pf.content_id = req.content_id;
        pf.level_min  = req.level_min;
        pf.level_max  = req.level_max;
        pf.arena_type = req.arena_type;
        pf.stamped_ms = GameTime::GetGameTimeMS();
        pending_finish_.push_back(pf);
    }
    else
    {
        // No member could join — don't leave a dangling 1-man group.
        g->Disband();
    }

    return added;
}

namespace {
// D.4 level-bracket → LFG dungeon_id mapping. Picks one classic
// dungeon entry per bracket — bots queue for that dungeon on
// DungeonNight. The IDs reference LFGDungeons.db2 entries; values
// chosen so a level-bracketed bot can actually queue (TC's LFG mgr
// rejects bots outside the bracket).
//   bracket           dungeon         lfg_dungeon_id
//   L15-L24           Ragefire Chasm  1
//   L17-L26           Wailing Caverns 2
//   L29-L38           Scarlet Mon.    8
//   L60+              random heroic   N (broad range)
uint32 PickDungeonForLevel(uint8 lvl)
{
    if (lvl >= 60) return 285;   // BfA Freehold heroic ~ filler; LFG mgr accepts cap-tier
    if (lvl >= 50) return 12;    // ZG-tier
    if (lvl >= 30) return 8;     // Scarlet Monastery (Library)
    if (lvl >= 20) return 2;     // Wailing Caverns
    return 1;                    // Ragefire Chasm (L15-L24)
}
} // anonymous

void BotGroupBuilder::DrainPending(uint32 now_ms)
{
    if (pending_finish_.empty()) return;

    // Iterate forward, replace with completed-mark indices, then erase.
    std::vector<size_t> to_erase;
    for (size_t i = 0; i < pending_finish_.size(); ++i)
    {
        PendingFinish& pf = pending_finish_[i];
        const uint32 age = now_ms - pf.stamped_ms;

        // Drop stale records (group never formed, leader disconnected,
        // etc.) without firing.
        if (age > kPendingFinishMaxAgeMs)
        {
            TC_LOG_INFO("playerbot.v2",
                "[BotGroupBuilder] DrainPending: leader_low={} aged out (age_ms={})",
                pf.leader_low, age);
            to_erase.push_back(i);
            continue;
        }

        // Need at least kPendingFinishGraceMs for invitees to accept.
        if (age < kPendingFinishGraceMs) continue;

        Player* leader = ObjectAccessor::FindConnectedPlayer(
            ObjectGuid::Create<HighGuid::Player>(pf.leader_low));
        if (!leader || !leader->IsInWorld())
        {
            TC_LOG_INFO("playerbot.v2",
                "[BotGroupBuilder] DrainPending: leader_low={} not in world; dropping",
                pf.leader_low);
            to_erase.push_back(i);
            continue;
        }
        Group* g = leader->GetGroup();
        if (!g || g->GetMembersCount() < 2)
        {
            // Group didn't actually form (invites rejected / timed out).
            // Leave the record alive until kPendingFinishMaxAgeMs in case
            // the accept just hasn't propagated yet.
            continue;
        }

        // Fire content-specific finish based on source signal.
        if (pf.source == CoordSignal::GuildEventForming)
        {
            // content_id is the GuildEventKind (uint8 cast):
            //   2 = RaidNight, 3 = DungeonNight, 4 = BgNight.
            switch (pf.content_id)
            {
                case 3: // DungeonNight
                {
                    Intent it{};
                    it.bot_id = pf.leader_low;
                    LfgQueueIntent lfg{};
                    lfg.dungeon_or_bg_id = PickDungeonForLevel(pf.level_min);
                    lfg.role             = Role::Dps;  // leader queues as DPS by default
                    it.body = QueueIntent{lfg};
                    Services::Intents(pf.leader_low).push(std::move(it));
                    TC_LOG_INFO("playerbot.v2",
                        "[BotGroupBuilder] DrainPending: DungeonNight queue dungeon_id={} leader_low={}",
                        lfg.dungeon_or_bg_id, pf.leader_low);
                    break;
                }
                case 4: // BgNight: a battleground the leader's level is allowed into (queue tactics guild rows, else the four)
                {
                    uint8 const lvl = leader->GetLevel();
                    std::vector<uint32> picks = ::Playerbot::V2::Fleet::QueueTactics::GuildPicks("bg_night", lvl);
                    if (picks.empty())
                        picks = { 2, 3, 1, 1157 };
                    std::erase_if(picks, [lvl](uint32 id)
                    {
                        BattlegroundTemplate const* t = sBattlegroundMgr->GetBattlegroundTemplateByTypeId(BattlegroundTypeId(id));
                        return !t || t->IsArena() || t->MapIDs.empty() ||
                               !DB2Manager::GetBattlegroundBracketByLevel(t->MapIDs.front(), lvl);
                    });
                    if (picks.empty())
                        break;
                    uint32 const bg_type = picks[urand(0, uint32(picks.size()) - 1)];
                    Intent it{};
                    it.bot_id = pf.leader_low;
                    BgQueueIntent bg{};
                    bg.battlemaster = ObjectGuid::Empty;  // queue-from-anywhere
                    bg.bg_type_id   = bg_type;
                    it.body = QueueIntent{bg};
                    Services::Intents(pf.leader_low).push(std::move(it));
                    TC_LOG_INFO("playerbot.v2",
                        "[BotGroupBuilder] DrainPending: BgNight queue bg_type={} leader_low={}", bg_type, pf.leader_low);
                    break;
                }
                case 2: // RaidNight: the guild gathers at a raid's door (queue tactics guild rows, else Molten Core)
                {
                    std::vector<uint32> raids = ::Playerbot::V2::Fleet::QueueTactics::GuildPicks("raid_night", leader->GetLevel());
                    if (raids.empty())
                        raids = { 409 };   // Molten Core, in Blackrock Mountain
                    uint32 const raid = raids[urand(0, uint32(raids.size()) - 1)];
                    if (MapEntry const* me = sMapStore.LookupEntry(raid))
                    {
                        int32 ent_map = 0; float ex = 0, ey = 0;
                        if (me->GetEntrancePos(ent_map, ex, ey) && ent_map >= 0)
                        {
                            // The travel pipeline takes the leader there (taxi, boats, walking); the group follows its leader.
                            if (BotAI* ai = Services::Registry().ai(pf.leader_low))
                                ai->set_manual_travel(uint32(ent_map), ex, ey, leader->GetPositionZ());
                            TC_LOG_INFO("playerbot.v2",
                                "[BotGroupBuilder] DrainPending: RaidNight travel to map {} door leader_low={} ent_map={} pos=({:.1f},{:.1f})",
                                raid, pf.leader_low, ent_map, ex, ey);
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }
        else if (pf.source == CoordSignal::BgTeamForming)
        {
            // Leader queues the formed premade for the specific BG that
            // triggered the formation (content_id = bg_type_id).
            Intent it{};
            it.bot_id = pf.leader_low;
            BgQueueIntent bg{};
            bg.battlemaster = ObjectGuid::Empty;
            bg.bg_type_id   = static_cast<uint16>(pf.content_id);
            it.body = QueueIntent{bg};
            Services::Intents(pf.leader_low).push(std::move(it));
            TC_LOG_INFO("playerbot.v2",
                "[BotGroupBuilder] DrainPending: BgTeamForming queue bg_type={} leader_low={}",
                pf.content_id, pf.leader_low);
        }
        else if (pf.source == CoordSignal::ArenaTeamForming)
        {
            // Leader queues the formed arena group for the skirmish.
            // content_id = arena BattlemasterList id; arena_type = team
            // size. api.bg_queue routes this through the Arena queue id and
            // rejects (Locked) if the group hasn't reached arena_type size,
            // so an undersized formation simply ages out without queuing.
            Intent it{};
            it.bot_id = pf.leader_low;
            BgQueueIntent bg{};
            bg.battlemaster = ObjectGuid::Empty;
            bg.bg_type_id   = static_cast<uint16>(pf.content_id);
            bg.arena_type   = pf.arena_type;
            it.body = QueueIntent{bg};
            Services::Intents(pf.leader_low).push(std::move(it));
            TC_LOG_INFO("playerbot.v2",
                "[BotGroupBuilder] DrainPending: ArenaTeamForming queue arena_bml={} arena_type={} leader_low={}",
                pf.content_id, uint32(pf.arena_type), pf.leader_low);
        }
        else if (pf.source == CoordSignal::LfgTankNeeded ||
                 pf.source == CoordSignal::LfgHealerNeeded ||
                 pf.source == CoordSignal::LfgDpsNeeded)
        {
            // Role-fill signals: leader queues the (small) formed group
            // for the requesting player's dungeon.
            Intent it{};
            it.bot_id = pf.leader_low;
            LfgQueueIntent lfg{};
            lfg.dungeon_or_bg_id = pf.content_id;
            lfg.role             = (pf.source == CoordSignal::LfgTankNeeded)   ? Role::Tank
                                 : (pf.source == CoordSignal::LfgHealerNeeded) ? Role::Healer
                                                                                : Role::Dps;
            it.body = QueueIntent{lfg};
            Services::Intents(pf.leader_low).push(std::move(it));
            TC_LOG_INFO("playerbot.v2",
                "[BotGroupBuilder] DrainPending: Lfg fill queue dungeon_id={} leader_low={}",
                pf.content_id, pf.leader_low);
        }
        // OwnerSquadAssemble / WorldBossSpotted / MPlusKeyForming:
        // group formation alone is sufficient finish for these — no
        // queue start needed (owner directs from there; world boss is
        // walked to manually; M+ needs a key insert which is its own
        // intent shape). Mark complete.

        to_erase.push_back(i);
    }

    if (!to_erase.empty())
    {
        // Erase back-to-front to keep indices stable.
        for (auto rit = to_erase.rbegin(); rit != to_erase.rend(); ++rit)
            pending_finish_.erase(pending_finish_.begin() + *rit);
    }
}

void BotGroupBuilder::OnGuildEventForming(CoordEvent const& ev)
{
    GroupRequest req{};
    req.source       = ev.kind;
    req.guild_id     = ev.origin_low;        // event publishes guild_id as origin
    req.content_id   = ev.content_id;        // event_kind as uint8
    req.level_min    = ev.level_min;
    req.level_max    = ev.level_max;
    req.faction_mask = ev.faction_mask;
    // Event-kind heuristic for required size:
    //   1 (TavernParty)  - no group needed, skip
    //   2 (RaidNight)    - 10
    //   3 (DungeonNight) - 5
    //   4 (BgNight)      - 5 (premade group; queue handles up-fill)
    switch (ev.content_id)
    {
        case 2:  req.required = 10; req.want_tank = 2; req.want_healer = 2; req.want_dps = 6; break;
        case 3:
            // Dungeon night: the classic client has no dungeon finder queue, so the guild lists a group of its members in the Group
            // Finder (a dungeon their levels fit) for players to join, as a guild posts its dungeon run (LfgBotFill.cpp).
            ::Playerbot::V2::LfgQueueGuildDungeonNight(ev.origin_low, (ev.faction_mask & 1u) != 0);
            return;
        case 4:  req.required = 5;  break;
        default: return;
    }
    BuildGroup(req);
}

void BotGroupBuilder::OnLfgRoleNeeded(CoordEvent const& ev)
{
    // LFG single-slot fill. Required = 1, role inferred from signal.
    GroupRequest req{};
    req.source       = ev.kind;
    req.required     = 1;
    req.faction_mask = ev.faction_mask;
    req.level_min    = ev.level_min;
    req.level_max    = ev.level_max;
    req.content_id   = ev.content_id;
    switch (ev.kind)
    {
        case CoordSignal::LfgTankNeeded:   req.want_tank = 1; break;
        case CoordSignal::LfgHealerNeeded: req.want_healer = 1; break;
        case CoordSignal::LfgDpsNeeded:    req.want_dps = 1; break;
        default: return;
    }
    BuildGroup(req);
}

void BotGroupBuilder::OnBgTeamForming(CoordEvent const& ev)
{
    // BG queue fill: 5-bot premade for cohesion; the BG itself will
    // be up-filled by the queue server-side. content_id = bg_type_id.
    // Cooldown per (origin, bg type): nothing else dedupes this signal (audit B 1.1).
    {
        uint64 const key = (uint64(ev.origin_low) << 16) ^ uint64(ev.content_id & 0xFFFF);
        uint32 const now = getMSTime();
        std::lock_guard<std::mutex> lk(bg_premade_mu_);
        auto const it = bg_premade_last_ms_.find(key);
        if (it != bg_premade_last_ms_.end() && getMSTimeDiff(it->second, now) < kBgPremadeCooldownMs)
        {
            TC_LOG_INFO("playerbot.v2", "[BotGroupBuilder] BgTeamForming for origin={} bg_type={} ignored: premade formed {} s ago",
                        ev.origin_low, ev.content_id, getMSTimeDiff(it->second, now) / 1000u);
            return;
        }
        bg_premade_last_ms_[key] = now;
        if (bg_premade_last_ms_.size() > 256)
            for (auto i = bg_premade_last_ms_.begin(); i != bg_premade_last_ms_.end();)
                i = getMSTimeDiff(i->second, now) > kBgPremadeCooldownMs ? bg_premade_last_ms_.erase(i) : std::next(i);
    }
    GroupRequest req{};
    req.source       = ev.kind;
    req.required     = 5;
    req.faction_mask = ev.faction_mask;
    req.level_min    = ev.level_min;
    req.level_max    = ev.level_max;
    req.content_id   = ev.content_id;
    // Queue tactics: a premade brings its healer(s), the rest deal damage (Fleet/QueueTactics.h).
    if (uint32 const h = std::min<uint32>(::Playerbot::V2::Fleet::QueueTactics::BgPremadeHealers(), req.required))
    {
        req.want_healer = uint8(h);
        req.want_dps    = uint8(req.required - h);
    }
    BuildGroup(req);
    // Post-form: queue the group for BG via the leader's intent queue.
    // Deferred to D.4 — needs BgQueueIntent integration with group
    // (existing intent queues solo only). Today the formed group
    // simply exists; players see them clustered + advertising via
    // the guild_event:staging_chat rule.
}

void BotGroupBuilder::OnArenaTeamForming(CoordEvent const& ev)
{
    // Arena skirmish team formation. content_id = arena BattlemasterList
    // id (4=Nagrand / 6=AllArenas / 8=Ruins); arena_type = team size
    // (2/3/5). Form EXACTLY arena_type bots into a group; the leader
    // queues the group for the arena skirmish in DrainPending (~10s later,
    // once the invitees have accepted). One CoordEvent is published per
    // faction by SeedArenaMatches, so each call here builds one side.
    if (ev.arena_type != 2 && ev.arena_type != 3 && ev.arena_type != 5)
    {
        TC_LOG_INFO("playerbot.v2",
            "[BotGroupBuilder] OnArenaTeamForming: bad arena_type={} content_id={}; skipping",
            uint32(ev.arena_type), ev.content_id);
        return;
    }
    GroupRequest req{};
    req.source       = ev.kind;
    req.required     = ev.arena_type;     // 2v2 → 2 bots, etc.
    req.faction_mask = ev.faction_mask;
    req.level_min    = ev.level_min;
    req.level_max    = ev.level_max;
    req.content_id   = ev.content_id;     // arena BattlemasterList id
    req.arena_type   = ev.arena_type;
    // Queue tactics: a team with a healer, as players' teams are (healer + damage in 2v2, healer + two in 3v3).
    if (uint32 const h = std::min<uint32>(::Playerbot::V2::Fleet::QueueTactics::ArenaHealers(ev.arena_type), req.required - 1u))
    {
        req.want_healer = uint8(h);
        req.want_dps    = uint8(req.required - h);
    }
    BuildGroup(req);
}

void BotGroupBuilder::OnOwnerSquadAssemble(CoordEvent const& ev)
{
    // Owner squad assemble. origin_low is the owner player guid_low.
    // Pick all owned bots within the owner's range; faction_mask is
    // the owner's faction; no level filter.
    GroupRequest req{};
    req.source       = ev.kind;
    req.required     = 4;        // a player + 4 bots = full party
    req.faction_mask = ev.faction_mask;
    BuildGroup(req);
}

void BotGroupBuilder::OnWorldBossSpotted(CoordEvent const& ev)
{
    // World-boss response (Fleet/WorldBossResponder, docs/playerbot/WORLD_BOSS_RESPONSE.md): one raid group of free world bots of
    // the event's faction, MinBots..MaxBots, of MinLevel and up, within DetectionRadius of the boss, nearest first, with tanks and
    // healers (WorldBoss::RoleMixFor). The responder accepts the group and reserves its members, or refuses it (then it is
    // disbanded here). The gathering and the attack are the responder's; DrainPending has nothing to do for this signal.
    Fleet::WorldBossResponder& responder = Fleet::WorldBossResponder::Get();
    WorldBoss::Settings const s = responder.SettingsNow();
    if (!s.enable || ev.target_low == 0)
        return;
    WorldBoss::RoleMix const mix = WorldBoss::RoleMixFor(s.max_bots);
    GroupRequest req{};
    req.source       = ev.kind;
    req.required     = uint8(s.max_bots);
    req.min_required = uint8(s.min_bots);
    req.want_tank    = mix.tanks;
    req.want_healer  = mix.healers;
    req.want_dps     = mix.dps;
    req.faction_mask = ev.faction_mask;
    req.level_min    = ev.level_min ? ev.level_min : s.min_level;
    req.content_id   = ev.content_id;
    req.world_boss   = true;
    req.near_map     = ev.map_id;
    req.near_x       = ev.x;
    req.near_y       = ev.y;
    req.near_radius  = s.detection_radius;

    uint64 leader_low = 0;
    uint32 const added = BuildGroup(req, &leader_low);
    Player* leader = leader_low ? ObjectAccessor::FindConnectedPlayer(ObjectGuid::Create<HighGuid::Player>(leader_low)) : nullptr;
    Group* g = leader ? leader->GetGroup() : nullptr;
    if (added == 0 || !g)
    {
        responder.OnFormFailed(ev.target_low, ev.faction_mask);
        return;
    }
    std::vector<uint64> members;
    members.push_back(leader_low);
    for (auto const& slot : g->GetMemberSlots())
        if (slot.guid.GetCounter() != leader_low)
            members.push_back(slot.guid.GetCounter());
    if (!responder.OnGroupFormed(ev.target_low, ev.faction_mask, leader_low, g->GetGUID().GetCounter(), members))
    {
        // Too small after the invites (or the event ended meanwhile): no half group is left behind.
        g->Disband();
        responder.OnFormFailed(ev.target_low, ev.faction_mask);
        return;
    }
    // The pending-finish record BuildGroup stamped has nothing to fire for a world boss: drop it now.
    pending_finish_.erase(std::remove_if(pending_finish_.begin(), pending_finish_.end(),
        [&](PendingFinish const& pf) { return pf.leader_low == leader_low && pf.source == CoordSignal::WorldBossSpotted; }),
        pending_finish_.end());
}

void BotGroupBuilder::OnMPlusKeyForming(CoordEvent const& ev)
{
    // M+ keystone: 5-man with strict role mix. Publisher is stubbed
    // (M+ scheduling not implemented); handler ready.
    GroupRequest req{};
    req.source       = ev.kind;
    req.required     = 5;
    req.want_tank    = 1;
    req.want_healer  = 1;
    req.want_dps     = 3;
    req.faction_mask = ev.faction_mask;
    req.level_min    = 60;
    req.content_id   = ev.content_id;
    BuildGroup(req);
}

} // namespace Playerbot::V2
