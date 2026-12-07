# Karrz 0.1.41: bots

The bot part of Karrz1/ForeverCore `forever-bots` from 0.1.40 (`909a69a07d`, ported in `karrz-0140-bots.md`) to 0.1.41
(`d997ff5b6f`, after his merge `ebbfd25e8c` of core 0.1.41 into the bots branch), taken as a three-way patch of
`src/modules/PlayerbotV2` and `sql/playerbot_v2` onto ours. Karrz's core 0.1.41 squash (`0b3aaea353`) changes no file of the module;
the rest of it comes in its own PRs. Also in this PR: a core fix for Karrz-playerbots-wow-forever issue #51 (see the end).

## What the bots get

- Self bot (`.playerbot self`, `Bot/SelfControl.h`, `Session/SelfBotController`): a player's own character played by the bot brain,
  with per-feature switches, roles, saved profiles (`playerbot_v2_squad_preset` rows named `self:<name>`), avoidance; it never hearths
  or leaves a dungeon on its own and keeps still at loot. Gear changes (`autoequip`) are off by default.
- Bot chat in every client language (deDE, esES, esMX, frFR, koKR, ptBR, zhCN, zhTW beside enUS and ruRU): `Util/BotLocale*.cpp`,
  `Bot/Conversation/ConvLang*.cpp`, `Api/BotLanguage`, with name lists per language (`Fleet/Names/`, `Fleet/BotLocaleNamePicker`).
- `.playerbot surnames [fill]`: counts the bots with no last name and gives them one (changed for Everlake, see below).
- Talent builds, rotations, levelling shaman, raid fill (scoon's DPS patches 2 and 3), Heroic Strike / Cleave queueing, mage
  Flamestrike on packs, paladin tanks and Ret top the group up out of combat when there is no healer, the leader's auto-skull skips
  sheeped or marked mobs, lazy key: Retribution priority, no Hammer of Justice, better Consecration, a /startattack-style swing.
- Sell and trade orders ("sell all", "sell junk", "sell <item>", "trade me"), party sell words.
- Gatherings: a role-play `/say` style (`Playerbot.World.Gathering.TalkStyle = rp`, default `players` unchanged), "stop" cancels a looped
  emote, small chat models' replies handled better (`tools/bot_bridge_ollama.py`).
- Bots reach quest objects guarded by mobs; bots step out of the Fel Ancient's Fel Cracks (`Bot/Dungeon/ScriptedGroundHazards.h`,
  fed into the ground hazards in `BotSnapshotBuilder.cpp`); City of Dalaran (map 2959) in the bot dungeon finder
  (`Playerbot.Lfg.BotGroups.Activities`, `DungeonFinderPlan.h`).
- Routes: Blackrock Depths through the Ring of Law to Pyromancer Loregrain, Shaper's Terrace by the green Archival Panel (Vitrix and
  the other panel bosses come when the tank uses the panel, `ShapersTerraceScript.cpp`).
- ForeverBots add-on 0.6.25 (`ForeverBots_Spec.lua` and the rest), the licence notice (`NOTICE.md`, including Karrz's `c85930b4fd`:
  Forever Combat Nameplates is listed with the project's own GPL-2.0-or-later code; our root `NOTICE.md` never named its author, so
  only the module notice changes), `BOT_COMMANDS.md`.

## Migrations (renumbered)

Ours went up to 0090 (0085-0090 are the place-tactics work, #205-#213); no open PR or branch adds one. Karrz's three new ones:

| Karrz | Ours | What |
|-------|------|------|
| 0072 | **0091** | Blackrock Depths route through the Ring of Law (281 crumbs) |
| 0073 | **0092** | the same route with a crumb on the Ring of Law's trigger (area trigger 1526) |
| 0074 | **0093** | Shaper's Terrace route by the green panel (228 crumbs) |

Each file's header and its references follow (his 0070 is our 0082, his 0068 our 0080, his 0072 our 0091), and so do the comments in
`BlackrockDepthsScript.cpp`, `ShapersTerraceScript.cpp` and `Diagnostics/ScenarioDefs.h`. Checked before renumbering: the rows our
0051 (Blackrock Depths) and 0082 (Shaper's Terrace) hold are the same as his 0051 / 0070 that his new routes rebuild. Each file
deletes the map's route and inserts it again, so it can run twice. No characters migration in this range
(`kRequiredCharactersMigration` unchanged); the self bot profiles use the existing `playerbot_v2_squad_preset` table. The "self bot"
in Karrz's notes is code, not a migration. `sql/playerbot_v2/README.md` lists them.

## Conflicts

- `BotSnapshotBuilder.cpp`: both. Our group Warning pings (`BotPings::WarningZonesNear`) and his scripted ground hazards are both fed
  into `gh_by_dist` before the sort.
- `ShapersTerraceScript.cpp` header comment: his (new route), with 0093.
- `conf/playerbot.conf.dist`: our `Playerbot.Ping.*` block kept, his new `Playerbot.Language.Enable` text and the
  `Playerbot.Localization.*` options taken.
- `Addon/ForeverBots/ForeverBots.lua`: ours. We had already sent the lazy keys with `/s` (`42ed1465a0`); he made the same fix with a
  second copy of the comment.

## Changed for Everlake

- **`.playerbot surnames fill`** (`Commands/cs_playerbot_v2.cpp`): his calls `AcquireSurname(race, gender)`, whose surnames repeat.
  Ours uses the name-aware `AcquireSurname(name, race, gender)` (his race tables first, then our `BotSurnames`, each full name checked
  against characters and the player reservations of every realm) and updates the name cache after each pick, so two bots of the same
  first name in one run cannot take the same full name.
- **Bot names**: his language list (`LocaleNamePicker::Pick`) comes first in `BotComposition::Roll`, but with the default
  `Playerbot.Localization.NameLocale = "default"` on an English realm it is off, and names come from the database pools as before. Our
  full-name check in `BotCharacterFactory` still runs on whatever surname `Roll` picked.
- **`Fleet/InstanceGroupCap.h`**: his reads `InstanceMap::GetPlayerCapacity()`, part of his core 0.1.41 option `Instance.MaxPlayers.*`
  that is not in this tree. Kept `GetMaxPlayers()`; switch it when that core option is ported.
- **`Bot/BotCommandParser.cpp`**: "sell <item>" uses `tail_after`, which our warning cleanup (`7bf619c488`) had removed as unused. Put
  back. Our place / instance / quest tactics hooks in this file are untouched (his hunks applied around them).

## Left out

- Karrz's tests (`tests/game/ClassicSelfControl.cpp`, `ClassicBotLocaleLangs.cpp`, `ClassicBotLocaleNames.cpp`,
  `ClassicBotConversation.cpp`, `ClassicGathering.cpp`, ...): this fork carries its own tests only.
- `sql/custom/world/2026_12_01_92_world_forever_battle_of_darrowshire.sql` (in his bots range, not his core squash): the `ScriptName`s
  for the Battle of Darrowshire. The scripts it names (`classic_go_darrowshire_trigger`, `classic_npc_joseph_redpath`) are in his core
  squash, not in our tree yet; the SQL alone would take creature 10936's AI away. It belongs with the core PR that ports
  `classic_eastern_plaguelands.cpp`.
- Nothing about hired bots changed in this range (`Hire/` untouched, `Playerbot.Hire.Mode` stays 0). No Naxxramas code in this range.

## Config defaults

No existing default changed except one more dungeon in `Playerbot.Lfg.BotGroups.Activities` (229376: City of Dalaran, map 2959,
28-35). New: `Playerbot.Localization.DefaultLocale = "auto"`, `Playerbot.Localization.NameLocale = "default"`, the `rp` choice of
`Playerbot.World.Gathering.TalkStyle` (default stays `players`), self bot `autoequip` off.

## Core: rogue combo points on a missed special attack (issue #51)

Karrz1/Karrz-playerbots-wow-forever #51: a Sinister Strike that misses, is dodged or parried still gave a combo point. This is core
spell code, not the bots (a bot rogue reads its combo points from the server like a player): in 1.60 a builder's combo point is a
`SPELL_EFFECT_ENERGIZE` of `POWER_COMBO_POINTS` on the caster. The caster is its own spell target and always "hits", so the point
landed whatever happened to the strike. `SPELL_ATTR1_DISCOUNT_POWER_ON_MISS` only covers points given as a negative power cost.

Fix in `Spell::EffectEnergize` (`SpellEffects.cpp`): for a combo-point energize on the player caster whose spell has an enemy explicit
target, if the cast is not triggered and that target's pre-rolled result is a miss, resist, dodge, parry, deflect, evade or immunity,
no point is given (and the combo target is not moved). A block or an absorb still counts as a hit. Triggered combo points (Ruthlessness,
Setup, Initiative, Boot Knife, the warrior's Overpower window) are left alone: they are not the strike itself. Shiv / Poisoned Knife,
whose combo point comes from a triggered off-hand strike, are not covered by this.

## Checked

- `clang++ -std=c++20 -fsyntax-only -Wall -Wextra` (macOS clang, no PCH) on all 91 changed or new `.cpp` files, `SpellEffects.cpp`
  included: no errors. The only warnings are `-Wmissing-field-initializers` (off in our CMake) and `ext_req` in
  `BotSnapshotBuilder.cpp`, which `origin/everlake` already has.
- **Not done:** a build and link (CI is the first), the migrations on a database, anything in game (self bot, languages, surnames
  command, the Blackrock Depths and Shaper's Terrace routes, the combo point fix).
- The Shaper's Terrace route expects live's panel bosses (Karrz's world `2026_12_01_60` and the instance script); the Blackrock Depths
  route expects the Ring of Law trigger. If the core / world PRs for 0.1.41 are not in, the Shaper's bots wait at panels for bosses
  that do not come.
