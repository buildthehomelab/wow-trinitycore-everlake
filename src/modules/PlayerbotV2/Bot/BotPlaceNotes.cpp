#include "BotPlaceNotes.h"

#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "StringFormat.h"

#include <unordered_map>

namespace Playerbot::BotPlaceNotes {

namespace {
std::unordered_map<uint32, std::string> g_notes;   // map id -> note
}

void Load()
{
    std::unordered_map<uint32, std::string> notes;
    std::string const shared = sConfigMgr->GetStringDefault("Playerbot.SharedDatabase", "playerbot", true);
    if (QueryResult res = CharacterDatabase.Query(Trinity::StringFormat(
            "SELECT map_id, note FROM `{}`.playerbot_v2_place_note WHERE enabled <> 0", shared).c_str()))
    {
        do
        {
            Field* f = res->Fetch();
            std::string note = f[1].GetString();
            if (!note.empty())
                notes[f[0].GetUInt32()] = std::move(note);
        } while (res->NextRow());
    }
    g_notes = std::move(notes);
    TC_LOG_INFO("server.loading", "[PlayerbotV2] Loaded {} dungeon / raid note(s) for the bots' chat.", g_notes.size());
}

std::string const* For(uint32 map_id)
{
    auto it = g_notes.find(map_id);
    return it == g_notes.end() ? nullptr : &it->second;
}

std::size_t Count()
{
    return g_notes.size();
}

} // namespace Playerbot::BotPlaceNotes
