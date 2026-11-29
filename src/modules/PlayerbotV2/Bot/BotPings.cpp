#include "BotPings.h"

#include "BotAI.h"
#include "BotCommandParser.h"
#include "BotRegistry.h"
#include "BotSnapshot.h"
#include "Services.h"
#include "Api/BotLanguage.h"
#include "Fleet/OwnerRegistry.h"
#include "Util/ConfigReader.h"

#include "Creature.h"
#include "GameTime.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "LFG.h"
#include "ObjectAccessor.h"
#include "PartyPackets.h"
#include "Player.h"
#include "WorldSession.h"
#include "fmt/format.h"

#include <algorithm>
#include <cctype>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

namespace Playerbot::BotPings {

namespace {

// ---- the player's own switch -------------------------------------------------------------------------------------------------
std::mutex                 g_off_mtx;
std::unordered_set<uint32> g_off_accounts;   // accounts that said "pings off"

// ---- Warning zones on the ground ---------------------------------------------------------------------------------------------
struct WarningZone
{
    uint64 group_low = 0;
    uint32 map_id = 0, instance_id = 0;
    float  x = 0.f, y = 0.f, z = 0.f, radius = 0.f;
    uint32 until_ms = 0;
};
constexpr size_t         kMaxZonesPerGroup = 4;
std::mutex               g_zone_mtx;
std::vector<WarningZone> g_zones;

// ---- short heal focus (Assist on a member) -----------------------------------------------------------------------------------
struct HealFocus
{
    std::vector<ObjectGuid> focus;    // what the ping set: the member, then the tanks
    std::vector<ObjectGuid> before;   // the owner's own "focus heal" list, put back when the ping's focus ends
    uint32                  until_ms = 0;
};
std::unordered_map<BotId, HealFocus> g_heal_focus;   // world thread

// ---- mobs a Warning / Not a threat ping put on the ignore list -----------------------------------------------------------------
// A ping is a "careful with that one", not the panel's hard Ignore target: the mob comes off the list as soon as it fights the
// sender's group, and after kPingIgnoreMs in any case.
struct PingIgnore
{
    uint32     account = 0;
    ObjectGuid sender;
    ObjectGuid mob;
    uint32     until_ms = 0;
};
std::vector<PingIgnore> g_ping_ignores;   // world thread
constexpr uint32 kPingIgnoreMs = 2u * 60u * 1000u;

// ---- what the bots already pinged ----------------------------------------------------------------------------------------------
struct GroupSendState
{
    uint32                                 last_ms = 0;
    std::unordered_map<uint64, uint32>     threat_pinged;   // mob guid counter -> when (one Threat ping per loose mob)
};
std::unordered_map<uint64, GroupSendState> g_group_send;   // group guid counter
struct BotSendState
{
    bool   in_combat = false;
    uint32 combat_since_ms = 0;
    bool   pull_pinged = false;   // this fight's Attack ping (tank)
    bool   mana_pinged = false;   // this fight's low mana ping (healer)
};
std::unordered_map<BotId, BotSendState> g_bot_send;
uint32 g_pin_frame = 0x70000000u;   // the client keys pins by sender + frame id; bots number theirs from here

constexpr std::chrono::milliseconds kPingShowMs{5000};
constexpr uint32 kPullPingWindowMs   = 4000;    // the tank's Attack ping only right at the start of its fight
constexpr uint32 kThreatRepingMs     = 30000;   // the same loose mob is not pinged again this soon
constexpr float  kSendRangeYd        = 80.0f;   // a bot pings only for a player this close

uint32 AccountOf(Player const* p)
{
    return p && p->GetSession() ? p->GetSession()->GetAccountId() : 0;
}

bool IsBot(Player const* p)
{
    return p && Services::Registry().has(p->GetGUID().GetCounter());
}

// The bots of `sender` in `group` that a group order reaches (his companions and the world bots he leads).
std::vector<Player*> OwnBots(Player* sender, Group* group)
{
    std::vector<Player*> out;
    for (GroupReference const& itr : group->GetMembers())
    {
        Player* m = itr.GetSource();
        if (!m || m == sender || !m->IsAlive() || !m->IsInWorld() || m->GetMapId() != sender->GetMapId())
            continue;
        if (!IsBot(m) || !BotCommandParser::ControlsForGroupOrder(sender, m))
            continue;
        out.push_back(m);
    }
    return out;
}

void Tell(Player* p, std::string const& line)
{
    if (p && p->GetSession())
        BotLanguage::LocalizedHandler(p->GetSession()).PSendSysMessage("%s", line.c_str());
}

// The order `word` for each bot in `bots` on `target`: the order acts on the sender's selection, which is put back afterwards.
void OrderOn(Player* sender, Unit* target, std::vector<Player*> const& bots, char const* word)
{
    if (bots.empty() || !target)
        return;
    ObjectGuid const had = sender->GetTarget();
    sender->SetSelection(target->GetGUID());
    for (Player* b : bots)
        BotCommandParser::DispatchSingle(sender, b, word, "party");   // the same as the word in party chat
    sender->SetSelection(had);
}

// The mob hitting `member` that the bots should go for: the closest living attacker the sender may attack.
Unit* AttackerOf(Player* sender, Unit* member)
{
    Unit* best = nullptr;
    float best_d = 0.f;
    for (Unit* a : member->getAttackers())
    {
        if (!a || !a->IsAlive() || a->IsPlayer() || !sender->IsValidAttackTarget(a))
            continue;
        float const d = a->GetDistance(member);
        if (!best || d < best_d) { best = a; best_d = d; }
    }
    return best;
}

// The same test the core makes for a player's ping (GroupHandler.cpp CanSendPing), for a bot.
bool BotMayPing(Player const* bot, Group const* group)
{
    if (group->IsLeader(bot->GetGUID()))
        return true;
    switch (group->GetRestrictPings())
    {
        case RestrictPingsTo::None:       return true;
        case RestrictPingsTo::Lead:       return false;
        case RestrictPingsTo::Assist:     return group->IsAssistant(bot->GetGUID());
        case RestrictPingsTo::TankHealer:
            return (group->GetLfgRoles(bot->GetGUID()) & (lfg::PLAYER_ROLE_TANK | lfg::PLAYER_ROLE_HEALER)) != 0;
    }
    return true;
}

// Sends `bot`'s unit ping to the real players of the group who want pings and can see the target.
bool SendUnitPing(Player* bot, Group* group, Unit* target, PingSubjectType type, bool status_text)
{
    WorldPackets::Party::ReceivePingUnit pkt;
    pkt.SenderGUID = bot->GetGUID();
    pkt.TargetGUID = target->GetGUID();
    pkt.Type = type;
    pkt.PinFrameID = ++g_pin_frame;
    pkt.PingDuration = kPingShowMs;
    pkt.Health = target->GetMaxHealth() ? float(target->GetHealth()) / float(target->GetMaxHealth()) : 1.0f;
    pkt.Mana = target->GetMaxPower(POWER_MANA) ? float(target->GetPower(POWER_MANA)) / float(target->GetMaxPower(POWER_MANA)) : 1.0f;
    pkt.IsUnitFrameStatusTextPing = status_text;
    pkt.Write();
    uint32 sent = 0;
    for (GroupReference const& itr : group->GetMembers())
    {
        Player* m = itr.GetSource();
        if (!m || m == bot || IsBot(m) || !m->GetSession() || m->GetSession()->IsBot() || !bot->IsInMap(m))
            continue;
        if (!PlayerWantsPings(AccountOf(m)) || !m->HaveAtClient(target) || m->GetDistance(bot) > kSendRangeYd)
            continue;
        m->SendDirectMessage(pkt.GetRawPacket());
        ++sent;
    }
    return sent > 0;
}

void EndHealFocus(BotId id, HealFocus const& f)
{
    if (BotAI* ai = Services::Registry().ai(id))
    {
        // The owner gave his own "focus heal" meanwhile: that one stays.
        if (ai->heal_only() == f.focus)
            ai->set_heal_only(f.before);
    }
}

bool HasRealPlayerWithPings(Group* group)
{
    for (GroupReference const& itr : group->GetMembers())
    {
        Player* m = itr.GetSource();
        if (m && !IsBot(m) && m->GetSession() && !m->GetSession()->IsBot() && PlayerWantsPings(AccountOf(m)))
            return true;
    }
    return false;
}

// One bot ping for this group, if any is due. Returns true when one went out.
bool SendForGroup(Group* group, GroupSendState& gs, uint32 now_ms, std::unordered_set<BotId>& seen)
{
    uint32 const low_mana = Services::Config().ping_low_mana_pct();
    bool sent = false;
    for (GroupReference const& itr : group->GetMembers())
    {
        Player* bot = itr.GetSource();
        if (!bot || !bot->IsInWorld() || !IsBot(bot))
            continue;
        BotId const id = bot->GetGUID().GetCounter();
        seen.insert(id);
        bool const fighting = bot->IsAlive() && bot->IsInCombat();
        auto [sit, fresh] = g_bot_send.try_emplace(id);
        BotSendState& st = sit->second;
        if (fresh && fighting)
            st = BotSendState{ true, now_ms, true, true };   // first seen mid-fight: not its pull
        else if (fighting != st.in_combat)
        {
            st = BotSendState{};
            st.in_combat = fighting;
            st.combat_since_ms = now_ms;
        }
        // Dungeons and raids only: in the open world every quest mob would be a pull or a loose mob.
        Map const* map = bot->GetMap();
        if (sent || !fighting || !map || !map->IsDungeon() || map->IsBattlegroundOrArena() || !BotMayPing(bot, group))
            continue;
        Role const role = BotCommandParser::BotRole(bot);

        // The tank's pull: Attack on the mob it opens on, once, right at the start of the fight.
        if (role == Role::Tank && !st.pull_pinged)
        {
            Unit* v = bot->GetVictim();
            if (now_ms - st.combat_since_ms > kPullPingWindowMs)
                st.pull_pinged = true;   // joined a fight already going: no pull to call
            else if (v && v->IsAlive() && !v->IsPlayer())
            {
                st.pull_pinged = true;
                if (SendUnitPing(bot, group, v, PingSubjectType::Attack, false))
                {
                    TC_LOG_INFO("playerbot.v2", "[ping_send] {} (tank) pings attack on {}", bot->GetName(), v->GetName());
                    sent = true;
                    continue;
                }
            }
        }

        // A mob loose on a bot that is not the tank: Threat on that mob.
        if (role != Role::Tank)
        {
            for (Unit* a : bot->getAttackers())
            {
                if (!a || !a->IsAlive() || a->IsPlayer() || a->GetVictim() != bot || !a->ToCreature())
                    continue;
                uint64 const key = a->GetGUID().GetCounter();
                auto it = gs.threat_pinged.find(key);
                if (it != gs.threat_pinged.end() && now_ms - it->second < kThreatRepingMs)
                    continue;
                gs.threat_pinged[key] = now_ms;
                if (SendUnitPing(bot, group, a, PingSubjectType::AlertThreat, false))
                {
                    TC_LOG_INFO("playerbot.v2", "[ping_send] {} ({}) pings threat on {} (it is hitting the bot)", bot->GetName(),
                                role == Role::Healer ? "healer" : "dps", a->GetName());
                    sent = true;
                }
                break;
            }
            if (sent)
                continue;
        }

        // A healer low on mana: Warning on itself, with the health / mana line in chat.
        if (role == Role::Healer && low_mana > 0 && !st.mana_pinged && bot->GetMaxPower(POWER_MANA) > 0 &&
            bot->GetPowerPct(POWER_MANA) < float(low_mana))
        {
            st.mana_pinged = true;
            if (SendUnitPing(bot, group, bot, PingSubjectType::Warning, true))
            {
                TC_LOG_INFO("playerbot.v2", "[ping_send] {} (healer) pings low mana ({:.0f}%)", bot->GetName(),
                            bot->GetPowerPct(POWER_MANA));
                sent = true;
            }
        }
    }
    return sent;
}

} // namespace

bool PlayerWantsPings(uint32 account_id)
{
    if (account_id == 0)
        return true;
    std::lock_guard lk(g_off_mtx);
    return !g_off_accounts.count(account_id);
}

bool ApplyPingsOrder(Player* sender, std::string const& line, char const* via)
{
    std::string n = line;
    std::transform(n.begin(), n.end(), n.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    n.erase(0, n.find_first_not_of(" \t"));
    n.erase(n.find_last_not_of(" \t") + 1);
    if (n != "pings" && n != "pings on" && n != "pings off" && n != "ping on" && n != "ping off")
        return false;
    uint32 const account = AccountOf(sender);
    if (account == 0)
        return false;
    bool on = PlayerWantsPings(account);
    if (n != "pings")
    {
        on = n.ends_with(" on");
        std::lock_guard lk(g_off_mtx);
        if (on) g_off_accounts.erase(account); else g_off_accounts.insert(account);
        TC_LOG_INFO("playerbot.v2", "[ping] {} ({}): pings {}", sender->GetName(), via ? via : "?", on ? "on" : "off");
    }
    ConfigReader const& cfg = Services::Config();
    std::string answer = on ? "Pings with your bots: on." : "Pings with your bots: off (say 'pings on' to turn them back on).";
    if (on && (!cfg.ping_react() || !cfg.ping_send()))
        answer += !cfg.ping_react() && !cfg.ping_send() ? " The realm has both turned off." :
                  !cfg.ping_react() ? " The realm has bots acting on pings turned off." : " The realm has bots sending pings turned off.";
    Tell(sender, answer);
    return true;
}

bool ReactToUnitPing(Player* sender, Group* group, Unit* target, uint8 type)
{
    uint32 const account = AccountOf(sender);
    uint32 const now_ms = GameTime::GetGameTimeMS();
    bool const hostile = !target->IsPlayer() && target->IsAlive() && sender->IsValidAttackTarget(target);

    if (hostile && (type == kPingAttack || type == kPingAssist))
    {
        if (Services::Owners().SetFightIgnore(account, target->GetGUID(), false, now_ms))
            TC_LOG_INFO("playerbot.v2", "[ping] {} pings attack on {}: off the ignore list", sender->GetName(), target->GetName());
        std::vector<Player*> const bots = OwnBots(sender, group);
        TC_LOG_INFO("playerbot.v2", "[ping] {} pings {} on {}: {} bots attack", sender->GetName(), type == kPingAttack ? "attack" : "assist",
                    target->GetName(), bots.size());
        OrderOn(sender, target, bots, "attack");
        return !bots.empty();
    }

    if (hostile && (type == kPingWarning || type == kPingAlertNotThreat))
    {
        bool const changed = Services::Owners().SetFightIgnore(account, target->GetGUID(), true, now_ms);
        if (changed)
            g_ping_ignores.push_back(PingIgnore{ account, sender->GetGUID(), target->GetGUID(), now_ms + kPingIgnoreMs });
        TC_LOG_INFO("playerbot.v2", "[ping] {} pings {} on {}: bots leave it alone{}", sender->GetName(),
                    type == kPingWarning ? "warning" : "not a threat", target->GetName(), changed ? "" : " (already)");
        if (changed)
            Tell(sender, fmt::format("Your bots leave {} alone until it attacks your group (ping Attack or Threat on it to send them in).",
                                     target->GetName()));
        return true;
    }

    if (hostile && type == kPingAlertThreat)
    {
        Services::Owners().SetFightIgnore(account, target->GetGUID(), false, now_ms);
        std::vector<Player*> tanks, rest;
        for (Player* b : OwnBots(sender, group))
            (BotCommandParser::BotRole(b) == Role::Tank ? tanks : rest).push_back(b);
        TC_LOG_INFO("playerbot.v2", "[ping] {} pings threat on {}: {} tanks take it", sender->GetName(), target->GetName(), tanks.size());
        // The tanks go for it (their rotation taunts a mob that is not on them); with no tank of his, everyone does.
        OrderOn(sender, target, tanks.empty() ? rest : tanks, "attack");
        return true;
    }

    // Assist on a group member (a player or a bot): help that one.
    Player* member = target->ToPlayer();
    if (type == kPingAssist && member && member->IsAlive() && member->GetGroup() == group)
    {
        Unit* attacker = AttackerOf(sender, member);
        uint32 const focus_ms = Services::Config().ping_heal_focus_ms();
        std::vector<Player*> fighters;
        uint32 healers = 0;
        // The healers' focus: the member, and the group's tanks so a tank is never left without heals. Only while the member is hurt.
        std::vector<ObjectGuid> focus{ member->GetGUID() };
        for (GroupReference const& itr : group->GetMembers())
            if (Player* t = itr.GetSource(); t && t != member &&
                ((IsBot(t) && BotCommandParser::BotRole(t) == Role::Tank) ||
                 (!IsBot(t) && (group->GetLfgRoles(t->GetGUID()) & lfg::PLAYER_ROLE_TANK))))
                focus.push_back(t->GetGUID());
        bool const hurt = member->GetHealthPct() < 95.0f;
        for (Player* b : OwnBots(sender, group))
        {
            if (b == member)
                continue;
            if (BotCommandParser::BotRole(b) == Role::Healer)
            {
                if (focus_ms == 0 || !hurt)
                    continue;
                BotAI* ai = Services::Registry().ai(b->GetGUID().GetCounter());
                if (!ai)
                    continue;
                BotId const id = b->GetGUID().GetCounter();
                auto it = g_heal_focus.find(id);
                std::vector<ObjectGuid> before = it != g_heal_focus.end() ? it->second.before : ai->heal_only();
                ai->set_heal_only(focus);
                g_heal_focus[id] = HealFocus{ focus, std::move(before), now_ms + focus_ms };
                ++healers;
                continue;
            }
            fighters.push_back(b);
        }
        if (attacker)
            OrderOn(sender, attacker, fighters, "attack");
        TC_LOG_INFO("playerbot.v2", "[ping] {} pings assist on {}: {} healers on it for {} s, {} bots on {}", sender->GetName(),
                    member->GetName(), healers, focus_ms / 1000, attacker ? fighters.size() : 0,
                    attacker ? attacker->GetName() : std::string("nothing (no mob on it)"));
        return healers > 0 || attacker;
    }
    return false;
}

bool ReactToPointPing(Player* sender, Group* group, Position const& point, uint8 type)
{
    if (type == kPingOnMyWay)
    {
        uint32 set = 0;
        for (Player* b : OwnBots(sender, group))
            if (BotAI* ai = Services::Registry().ai(b->GetGUID().GetCounter()))
            {
                ai->set_rally_point(sender->GetMapId(), point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
                ++set;
            }
        if (!set)
            return false;
        TC_LOG_INFO("playerbot.v2", "[ping] {} pings on my way to ({:.1f},{:.1f}): {} bots fall back there", sender->GetName(),
                    point.GetPositionX(), point.GetPositionY(), set);
        for (Player* b : OwnBots(sender, group))
            BotCommandParser::DispatchSingle(sender, b, "fallback", "party");
        return true;
    }
    if (type == kPingWarning)
    {
        Map const* map = sender->GetMap();
        if (!map || !map->IsDungeon() || map->IsBattlegroundOrArena())
            return false;   // the bots' step-out is a dungeon and raid rule
        WarningZone z;
        z.group_low = group->GetGUID().GetCounter();
        z.map_id = sender->GetMapId();
        z.instance_id = sender->GetInstanceId();
        z.x = point.GetPositionX(); z.y = point.GetPositionY(); z.z = point.GetPositionZ();
        z.radius = Services::Config().ping_warning_zone_yd();
        z.until_ms = GameTime::GetGameTimeMS() + Services::Config().ping_warning_zone_ms();
        {
            std::lock_guard lk(g_zone_mtx);
            uint32 const now_ms = GameTime::GetGameTimeMS();
            std::erase_if(g_zones, [now_ms](WarningZone const& w) { return int32(w.until_ms - now_ms) <= 0; });
            size_t mine = std::count_if(g_zones.begin(), g_zones.end(), [&](WarningZone const& w) { return w.group_low == z.group_low; });
            if (mine >= kMaxZonesPerGroup)
                g_zones.erase(std::find_if(g_zones.begin(), g_zones.end(), [&](WarningZone const& w) { return w.group_low == z.group_low; }));
            g_zones.push_back(z);
        }
        TC_LOG_INFO("playerbot.v2", "[ping] {} pings warning at ({:.1f},{:.1f}): bots keep {:.0f} yd off it for {} s", sender->GetName(),
                    z.x, z.y, z.radius, Services::Config().ping_warning_zone_ms() / 1000);
        return true;
    }
    return false;
}

void WarningZonesNear(uint64 group_low, uint32 map_id, uint32 instance_id, float x, float y, float z, float range,
                      std::vector<std::pair<float, GroundHazard>>& out)
{
    uint32 const now_ms = GameTime::GetGameTimeMS();
    std::lock_guard lk(g_zone_mtx);
    for (WarningZone const& w : g_zones)
    {
        if (w.group_low != group_low || w.map_id != map_id || w.instance_id != instance_id || int32(w.until_ms - now_ms) <= 0)
            continue;
        float const dx = w.x - x, dy = w.y - y, dz = w.z - z;
        float const d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > range * range)
            continue;
        out.push_back({ d2, GroundHazard{ w.x, w.y, w.z, w.radius, 0, ObjectGuid::Empty, GroundHazardSource::Ping } });
    }
}

void Tick(uint32 now_ms)
{
    std::erase_if(g_ping_ignores, [now_ms](PingIgnore const& pi)
    {
        Player* sender = ObjectAccessor::FindConnectedPlayer(pi.sender);
        Unit* mob = sender && sender->IsInWorld() ? ObjectAccessor::GetUnit(*sender, pi.mob) : nullptr;
        bool end = int32(pi.until_ms - now_ms) <= 0 || !sender;
        if (!end && mob && mob->IsAlive())
            if (Unit* v = mob->GetVictim())
                if (Player* vp = v->GetCharmerOrOwnerPlayerOrPlayerItself(); vp && (vp == sender || (vp->GetGroup() && vp->GetGroup() == sender->GetGroup())))
                {
                    end = true;
                    TC_LOG_INFO("playerbot.v2", "[ping] {} attacks {}'s group: off the ignore list", mob->GetName(), sender->GetName());
                }
        if (end)
            Services::Owners().SetFightIgnore(pi.account, pi.mob, false, now_ms);
        return end;
    });
    for (auto it = g_heal_focus.begin(); it != g_heal_focus.end();)
    {
        if (int32(it->second.until_ms - now_ms) > 0) { ++it; continue; }
        EndHealFocus(it->first, it->second);
        it = g_heal_focus.erase(it);
    }

    if (!Services::Config().ping_send())
        return;
    std::unordered_set<uint64> done_groups;
    std::unordered_set<BotId>  seen;
    uint32 const gap = Services::Config().ping_send_gap_ms();
    for (auto const& [guid, p] : ObjectAccessor::GetPlayers())
    {
        if (!p || !p->IsInWorld() || IsBot(p) || !p->GetSession() || p->GetSession()->IsBot())
            continue;
        Group* g = p->GetGroup();
        if (!g || !done_groups.insert(g->GetGUID().GetCounter()).second || !HasRealPlayerWithPings(g))
            continue;
        GroupSendState& gs = g_group_send[g->GetGUID().GetCounter()];
        std::erase_if(gs.threat_pinged, [now_ms](auto const& e) { return now_ms - e.second >= kThreatRepingMs; });
        if (now_ms - gs.last_ms < gap)
        {
            // Still keep each bot's fight state current, so a pull during the gap is not seen as a fight already going.
            for (GroupReference const& itr : g->GetMembers())
                if (Player* b = itr.GetSource(); b && IsBot(b))
                {
                    seen.insert(b->GetGUID().GetCounter());
                    bool const fighting = b->IsAlive() && b->IsInCombat();
                    auto [sit, fresh] = g_bot_send.try_emplace(b->GetGUID().GetCounter());
                    BotSendState& st = sit->second;
                    if (fresh && fighting) st = BotSendState{ true, now_ms, true, true };
                    else if (fighting != st.in_combat) { st = BotSendState{}; st.in_combat = fighting; st.combat_since_ms = now_ms; }
                }
            continue;
        }
        if (SendForGroup(g, gs, now_ms, seen))
            gs.last_ms = now_ms;
    }
    // Forget the bots and groups no longer in a group with a player.
    std::erase_if(g_bot_send, [&](auto const& e) { return !seen.count(e.first); });
    std::erase_if(g_group_send, [&](auto const& e) { return !done_groups.count(e.first); });
}

} // namespace Playerbot::BotPings
