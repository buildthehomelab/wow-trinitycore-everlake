// BotPlaceNotes - extra chat-model instructions for one dungeon or raid.
//
// Data: {Playerbot.SharedDatabase}.playerbot_v2_place_note (migration 0065): one row per map id, a few sentences of what a
// player who has run that place knows (its bosses in order, the doors and keys, the fights that wipe groups). A bot inside that
// map gets the note in its chat-model instructions (Playerbot.ChatModel) and in the bot bridge's `prompt` (Playerbot.Bridge),
// so it can answer "what's next?", "where is VanCleef?" or "how do we do Garr?" instead of the generic "don't invent places".
//
// Loaded by Module::Init and again by `.playerbot reload`; read and reloaded on the world thread only (the chat model builds
// its prompt there), so it needs no lock. Rows with enabled = 0 or empty text are skipped.
//
//   Playerbot.ChatModel.PlaceNotes   1   0 leaves the notes out of every prompt (the table is still loaded)

#pragma once

#include "Define.h"

#include <cstddef>
#include <string>

namespace Playerbot::BotPlaceNotes {

// Reads the table (world thread). Replaces whatever was loaded before.
void Load();

// The note for `map_id`, or null when that map has none.
std::string const* For(uint32 map_id);

// How many notes are loaded.
std::size_t Count();

} // namespace Playerbot::BotPlaceNotes
