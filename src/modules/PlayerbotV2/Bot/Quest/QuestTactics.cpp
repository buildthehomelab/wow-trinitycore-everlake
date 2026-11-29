// QuestTactics - see QuestTactics.h.

#include "Bot/Quest/QuestTactics.h"
#include "Bot/BotSnapshot.h"

#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Group.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedEscortAI.h"
#include "SmartAI.h"
#include "SmartScript.h"
#include "StringFormat.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

namespace Playerbot::QuestTactics {

namespace {

struct QuestRows
{
    bool skip  = false;
    bool group = false;
    bool solo  = false;
    std::vector<uint32>       kill_first;
    std::vector<QuestUseAtHp> use_at_hp;
    std::string               note;
};

struct Table
{
    std::unordered_map<uint32, QuestRows> by_quest;
    std::size_t rows = 0;
};

std::mutex                   g_mtx;
std::shared_ptr<Table const> g_table = std::make_shared<Table const>();

std::shared_ptr<Table const> Current()
{
    std::lock_guard<std::mutex> lock(g_mtx);
    return g_table;
}

QuestRows const* RowsFor(Table const& t, uint32 quest_id)
{
    auto it = t.by_quest.find(quest_id);
    return it == t.by_quest.end() ? nullptr : &it->second;
}

// QuestInfo.db2: 1 Group, 62 Raid.
constexpr uint32 kQuestInfoGroup = 1;
constexpr uint32 kQuestInfoRaid  = 62;

// The bot walks with an escort only this close (yards): further away it is someone else's, or it has run off.
constexpr float kEscortReach = 60.0f;

// The player an escort script runs for, or Empty.
ObjectGuid EscortInvoker(Creature* c)
{
    if (!c || !c->IsAlive() || !c->AI())
        return ObjectGuid::Empty;
    if (auto* e = dynamic_cast<EscortAI*>(c->AI()))
        return e->HasEscortState(STATE_ESCORT_ESCORTING) ? e->GetEventStarterGUID() : ObjectGuid::Empty;
    if (auto* s = dynamic_cast<SmartAI*>(c->AI()))
    {
        if (!s->HasEscortState(SMART_ESCORT_ESCORTING))
            return ObjectGuid::Empty;
        if (ObjectVector const* targets = s->GetScript()->GetStoredTargetVector(SMART_ESCORT_TARGETS, *c))
            if (!targets->empty() && targets->front() && targets->front()->IsPlayer())
                return targets->front()->GetGUID();
    }
    return ObjectGuid::Empty;
}

bool OursToEscort(Player* bot, ObjectGuid invoker)
{
    if (invoker.IsEmpty())
        return false;
    if (invoker == bot->GetGUID())
        return true;
    Group const* g = bot->GetGroup();
    return g && g->IsMember(invoker);
}

// The bot holds a quest the escort gives or takes, not done yet: without one the escort is not the bot's errand.
bool HoldsEscortQuest(Player* bot, uint32 entry)
{
    auto holds = [bot](QuestRelationResult const& rel)
    {
        for (uint32 qid : rel)
            if (bot->GetQuestStatus(qid) == QUEST_STATUS_INCOMPLETE)
                return true;
        return false;
    };
    return holds(sObjectMgr->GetCreatureQuestRelations(entry)) || holds(sObjectMgr->GetCreatureQuestInvolvedRelations(entry));
}

// An escort that has not moved kGiveUpYd in kStuckMs out of combat is stuck (a bad path, an evade loop, a script that never
// ends): the bot leaves it for kGiveUpMs.
constexpr float  kGiveUpYd = 5.0f;
constexpr uint32 kStuckMs  = 3u * 60u * 1000u;
constexpr uint32 kGiveUpMs = 10u * 60u * 1000u;

struct EscortTrack
{
    ObjectGuid guid;
    float      x = 0.f, y = 0.f;   // where it was when last seen moving
    uint32     still_since = 0;
    ObjectGuid given_up;
    uint32     given_up_until = 0;
};

// Per bot (guid low): the escort it walked with last tick, so one that walked out of the nearby list is kept, and the stuck watch.
std::mutex                                 g_escort_mtx;
std::unordered_map<uint64, EscortTrack>    g_escorts;

} // namespace

void Load()
{
    auto table = std::make_shared<Table>();
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT quest_id, kind, value, value2, pct, note FROM `{}`.playerbot_v2_quest_tactic WHERE enabled <> 0 ORDER BY id",
            shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            uint32 const quest = f[0].GetUInt32();
            std::string const kind = f[1].GetString();
            uint32 const value = f[2].GetUInt32();
            uint32 const value2 = f[3].GetUInt32();
            uint32 const pct = f[4].GetUInt32();
            if (!sObjectMgr->GetQuestTemplate(quest))
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] quest tactic: quest {} does not exist, row skipped.", quest);
                continue;
            }
            QuestRows& r = table->by_quest[quest];
            if (kind == "skip")
                r.skip = true;
            else if (kind == "group")
                r.group = true;
            else if (kind == "solo")
                r.solo = true;
            else if (kind == "kill_first")
            {
                if (!sObjectMgr->GetCreatureTemplate(value))
                {
                    TC_LOG_WARN("server.loading", "[PlayerbotV2] quest tactic: quest {} kill_first creature {} does not exist, row skipped.",
                        quest, value);
                    continue;
                }
                if (std::find(r.kill_first.begin(), r.kill_first.end(), value) == r.kill_first.end())
                    r.kill_first.push_back(value);
            }
            else if (kind == "use_at_hp")
            {
                if (!sObjectMgr->GetItemTemplate(value) || !sObjectMgr->GetCreatureTemplate(value2) || pct == 0 || pct > 100)
                {
                    TC_LOG_WARN("server.loading", "[PlayerbotV2] quest tactic: quest {} use_at_hp item {} creature {} pct {} is not valid, row skipped.",
                        quest, value, value2, pct);
                    continue;
                }
                r.use_at_hp.push_back({ quest, value, value2, uint8(pct) });
            }
            else if (kind == "note")
            {
                std::string note = f[5].GetString();
                if (note.empty())
                    continue;
                r.note = std::move(note);
            }
            else
            {
                TC_LOG_WARN("server.loading", "[PlayerbotV2] quest tactic: quest {} has unknown kind '{}', row skipped.", quest, kind);
                continue;
            }
            ++table->rows;
        } while (res->NextRow());
    }
    std::size_t const n = table->rows;
    {
        std::lock_guard<std::mutex> lock(g_mtx);
        g_table = std::move(table);
    }
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} quest tactic row(s) for the bots.", n);
}

std::size_t Count()
{
    return Current()->rows;
}

bool Skipped(uint32 quest_id)
{
    auto t = Current();
    QuestRows const* r = RowsFor(*t, quest_id);
    return r && r->skip;
}

bool NeedsGroup(Quest const* q)
{
    if (!q)
        return false;
    auto t = Current();
    QuestRows const* r = RowsFor(*t, q->GetQuestId());
    if (r && r->group)
        return true;
    if (r && r->solo)
        return false;
    uint32 const info = q->GetQuestInfoID();
    return info == kQuestInfoGroup || info == kQuestInfoRaid;
}

bool SoloBotLeaves(Player const* p, Quest const* q)
{
    return p && !p->GetGroup() && NeedsGroup(q);
}

std::string NoteFor(uint32 quest_id)
{
    auto t = Current();
    QuestRows const* r = RowsFor(*t, quest_id);
    return r ? r->note : std::string();
}

void BuildState(Player* bot, BotAI* /*ai*/, BotSnapshot& snap)
{
    QuestTacticState& out = snap.quest_tactics;
    out.reset();
    if (!bot || !bot->IsInWorld())
        return;

    // kill_first / use_at_hp of the quests in the log that are not done yet.
    auto t = Current();
    if (!t->by_quest.empty())
    {
        for (uint16 slot = 0; slot < MAX_QUEST_LOG_SIZE; ++slot)
        {
            uint32 const qid = bot->GetQuestSlotQuestId(slot);
            if (!qid || bot->GetQuestStatus(qid) != QUEST_STATUS_INCOMPLETE)
                continue;
            QuestRows const* r = RowsFor(*t, qid);
            if (!r || r->skip)
                continue;
            for (uint32 e : r->kill_first)
                if (std::find(out.kill_first.begin(), out.kill_first.end(), e) == out.kill_first.end())
                    out.kill_first.push_back(e);
            for (QuestUseAtHp const& u : r->use_at_hp)
                if (bot->HasItemCount(u.item, 1))
                    out.use_at_hp.push_back(u);
        }
    }

    // The escort: the one from last tick if it still runs for us, else a nearby friend whose escort does.
    uint64 const low = bot->GetGUID().GetCounter();
    uint32 const now = GameTime::GetGameTimeMS();
    EscortTrack track;
    {
        std::lock_guard<std::mutex> lock(g_escort_mtx);
        auto it = g_escorts.find(low);
        if (it != g_escorts.end())
            track = it->second;
    }
    bool const given_up_active = !track.given_up.IsEmpty() && int32(track.given_up_until - now) > 0;
    Creature* escort = nullptr;
    auto take = [&](ObjectGuid guid) -> bool
    {
        if (!guid.IsCreature() || (given_up_active && guid == track.given_up))
            return false;
        Creature* c = ObjectAccessor::GetCreature(*bot, guid);
        if (!c || c->GetMapId() != bot->GetMapId() || bot->GetDistance(c) > kEscortReach)
            return false;
        if (!OursToEscort(bot, EscortInvoker(c)) || !HoldsEscortQuest(bot, c->GetEntry()))
            return false;
        escort = c;
        return true;
    };
    if (track.guid.IsEmpty() || !take(track.guid))
        for (NearbyUnit const& u : snap.combat.nearby_friends)
            if (take(u.guid))
                break;
    if (escort)
    {
        if (escort->GetGUID() != track.guid || escort->IsInCombat() ||
            std::hypot(escort->GetPositionX() - track.x, escort->GetPositionY() - track.y) > kGiveUpYd)
        {
            track.guid = escort->GetGUID();
            track.x = escort->GetPositionX();
            track.y = escort->GetPositionY();
            track.still_since = now;
        }
        else if (now - track.still_since > kStuckMs)
        {
            TC_LOG_INFO("playerbot.v2", "[quest_escort] {} gives up on escort {} (entry {}): it has not moved for {} s",
                bot->GetName(), escort->GetGUID().ToString(), escort->GetEntry(), kStuckMs / 1000);
            track.given_up = escort->GetGUID();
            track.given_up_until = now + kGiveUpMs;
            track.guid = ObjectGuid::Empty;
            escort = nullptr;
        }
    }
    else
        track.guid = ObjectGuid::Empty;
    {
        std::lock_guard<std::mutex> lock(g_escort_mtx);
        if (track.guid.IsEmpty() && (track.given_up.IsEmpty() || int32(track.given_up_until - now) <= 0))
            g_escorts.erase(low);
        else
            g_escorts[low] = track;
    }
    if (escort)
    {
        out.escort_valid = true;
        out.escort = escort->GetGUID();
        out.escort_entry = escort->GetEntry();
        out.escort_x = escort->GetPositionX();
        out.escort_y = escort->GetPositionY();
        out.escort_z = escort->GetPositionZ();
        out.escort_moving = escort->isMoving();
        out.escort_in_combat = escort->IsInCombat();
    }
}

} // namespace Playerbot::QuestTactics
