# Karrz 0.1.40: bots

The bot part of Karrz1/ForeverCore `forever-bots` from 0.1.39.1 (`7509ecbfcc`, ported in `karrz-0139-bots.md`) to 0.1.40
(`909a69a07d`), taken as a three-way patch of `src/modules/PlayerbotV2` and `sql/playerbot_v2` onto ours, plus the two core pieces
the bots call. The rest of Karrz's 0.1.40 core (`fed11fd515`) comes in its own PR (`claude/karrz-0140-core`).

Commits in the range: PR 394 race/sex first names and surnames (`1f86c6ef66`, `4345001212`, `0e233adfd9`), PR 397 bot channel posts
name the mobs nearby (`b157c7f919`), hired bots as their own part `Hire/` (`69f6f6249c`), and the 0.1.40 bots commit (`909a69a07d`).

## What the bots get

- Dungeon routes and scripts for live's layouts: Shaper's Terrace (from live's landing, a one-way drop into the pool, not through the
  locked Titanic Door), Blackmaw Hold (from live's landing, the one-way fall to Varrox), Alcaz Prison (live's kill order, through the
  doors), Wailing Caverns (straight to Serpentis' cliff link), the Drowned City crumb off Marrow's dais.
- Bots open keyed doors; a rogue picks Alcaz Prison's locks (lockpicking raised to the level's cap, Thieves' Tools put in its bags).
- Gather tools: a bot that is given a profession gets its tool (Mining Pick, Blacksmith Hammer, Arclight Spanner, Skinning Knife,
  Fishing Pole) and one starter recipe per station craft; town residents work at forges, cooking fires and looms (longer bank / AH /
  craft stops, `Playerbot.World.Town.Linger*`, `CraftCast`, `CraftSound.*`, `Fixture.*`).
- Bot names: race and sex first names (`playerbots_race_names`) before the 107k generic pool; race-flavoured surnames
  (`playerbots_surnames`, `playerbots_surname_parts`).
- Bot channel posts name mobs that are really nearby (PR 397).
- Combat: prot warrior Charge opener in the open world, prot paladin self-heal, DPS bots wait for the tank's pull in a player's group
  (`PlayerbotV2.Threat.PartyPullDelayMs = 2000`), melee bots find a dry spot to hit a mob standing in lava (Ragnaros), breath from the
  server's own timer under water.
- A companion's "loot all" / "gather on" orders kept across relog (`owner_orders`), a player's own character as a bot keeps its spec.
- Battlegrounds: a bot port waits only for the humans who were really invited and drops the ones whose invite lapsed (no-shows), and
  counts a human once when the 20 s reminder fires the hook again. Bots keep the group lead where they should (a self bot keeps it).
- Dungeon finder: once the last boss is dead each bot says goodbye and leaves (`Playerbot.Dungeon.FinderGoodbye = 1`).
- `.playerbot lazy` (Session/LazyKey, Combat/LazyKey.h): a one-button rotation for players, every class but the warlock.
- Kel'Thuzad (Naxxramas 533): Karrz's fight plan, still being tuned (see below).
- Offline-candidate query takes each faction's own window (ForeverCore issue #386).

## Core pieces taken with it (for the core PR)

Only what the module calls; both are Karrz's `fed11fd515` hunks.

- `Player::BotSheathHold` / `SetBotSheathHold` and `m_botSheathHold` (`Player.h`), and the idle resheath in `Player::Update`
  (`Player.cpp`) that a hold skips and a fight clears. Taken verbatim, so the core PR's copy of the same hunk merges cleanly.
- `Player::GetMirrorTimerLeft` (`Player.h`): **changed**. Karrz's core has the old `int32 m_MirrorTimer[]`; ours has TrinityCore's
  `MirrorTimer` objects (`m_mirrorTimers`, `MIRROR_TIMER_BREATH`). Ours returns the timer's value while it runs and -1 when it is not
  running (full, or the player cannot drown), as his does; the module calls it with `MIRROR_TIMER_BREATH` instead of `BREATH_TIMER`.
  The core PR must not take Karrz's one-line body (it does not compile here).

## Hired bots: moved into `Hire/`

Karrz had taken hired bots out of his tree for a while and put them back as their own part. Ours had them in `Fleet/`. Taken as he
has it:

- `Fleet/HireBroker.cpp`, `Fleet/HireMgr.cpp`, `Fleet/HireMgr.h`, `Fleet/HirePolicy.h` moved to `Hire/` (the same code, include paths
  fixed; `Grade` / `Mode` now in `HireTypes.h`). `Fleet/HireBroker.h`'s `HireCompanionForOwner` / `CanHaveCompanionClass`
  declarations moved to `HireHooks.h`; `Hire/HireBroker.h` keeps only `AddSC_playerbot_v2_hire_broker`.
- New `HireHooks.h` / `.cpp` / `HireTypes.h` (core sub-library) and `Hire/HireModule.cpp`: the rest of the module asks
  `Fleet::Hiring()` instead of calling `HireMgr` directly. Callers changed: `Commands/cs_playerbot_v2.cpp` (`.bot hire` is now
  `Hiring().HandleCommand`, `AddCompanionFor` uses `CheckHire` / `OnHired` / `SignOnText`, `.bot call` upkeep, `.bot delete`),
  `Fleet/BotPopulationManager.cpp` (loans, grade health, gear override, and a new note on `gear` when hired bots override the mode),
  `LfgBotFill.cpp`, `Services.cpp`, `Session/AddonControl.cpp`, `PlayerbotV2Scripts.cpp` (`AddSC_playerbot_v2_hire()` or
  `AddSC_playerbot_v2_hire_off()`).
- CMake: `PLAYERBOT_V2_HIRE` (default 1) builds `Hire/` as `playerbot-v2-hire`.
- Nothing moved out of `Bot/BotCommandParser.cpp` (its change in this range is the stored owner orders).
- `Playerbot.Hire.Mode = 0` stays the default: bots are free, as before. The broker world SQL Karrz ships here is the same as ours.
  His new Westfall Sellsword Captain is world SQL in the core release (`2026_11_25_30_world_forever_westfall_sellsword.sql`), not here.

## Changed for Everlake

- **Names** (`Fleet/BotNamePool.*`, `Fleet/BotCharacterFactory.cpp`): ours is unique by full name (name + surname) and checks the
  player name reservations of every realm; Karrz's surnames repeat freely. Kept ours and put his under it: his race and sex first
  names are drawn first (his `Acquire(gender, race)`); the surname BotComposition rolls from his tables is kept when that full name is
  free, else `AcquireSurname(name, race, gender)` tries his tables 12 more times and then our built-in `BotSurnames` list. A bot always
  gets a surname (`Playerbot.Names.Surnames = 0` only skips the first roll). Legacy-bot surname assignment and reservation yield now
  pass the bot's sex. New `BotNamePool::FullNameFree`.
- **Migrations renumbered** (ours had none above 0053 but 9003; 0065-0072 belong to the bot-tactics work): Karrz 0060 -> 0073,
  0061 -> 0074, 0062 -> 0075, 0063 -> 0076, 0064 -> 0077, 0065 -> 0078, 0066 -> 0079, 0068 -> 0080, 0069 -> 0081, 0070 -> 0082,
  0071 -> 0083. Each file's version self-insert and its references to the others follow; the code's references too
  (`kRequiredCharactersMigration = 73`, the route comments in the Alcaz / Blackmaw / Shaper's scripts and ScenarioDefs, the name pool's
  missing-table warning). Karrz's 0067 is our 9003 (already ported, `93da80d3e8`): not taken; **0084** changes the one line
  he reworded ("more people should hit the tavern"). `sql/playerbot_v2/README.md` lists them.
- **BotSnapshotBuilder.cpp**: Karrz's diff moved a lot of code, and the three-way patch put one of his hunks in the wrong place. Rebuilt
  as his 0.1.40 file plus our own delta over 0.1.39.1 (BotPings warning zones, the pinned role, our caster-weapon flag name, the arena
  enemy, the removed unused constants), checked line by line.
- **Hire / text-pool conflicts**: Karrz's hook calls taken; our `minLevel` / finder tank level kept on `AddCompanionFor`,
  `LfgFillToSize`, `QueueCompanionSetup`; our `9003` comments kept; our arena "how to leave" message kept beside his invite count.
- **GuildRules.cpp**: his `std::size(...)` pool counts and the tavern dance on the plain quiet gate taken.
- Warnings CI would stop on: braces on a dangling else in `AmbientRules.cpp`, `[[maybe_unused]]` on `Lower` in `BotChatModelClient.cpp`.

## Left out

- Karrz's tests (`tests/game/ClassicLazyKey.cpp`, `ClassicTownErrand.cpp`, `ClassicFormation.cpp`, `ClassicBotSwim.cpp`,
  `ClassicHirePolicy.cpp`, ...): this fork carries its own tests only. Our `BotSwimRoute.cpp` / `BotSurnames.cpp` still match the
  headers (BotSwim.h only gained functions).
- `INSTALL-BOTS.md` (not in this fork).
- His 0.1.40 core changes beyond the two above (`fed11fd515`): the core PR. That includes `Loot.EnableAELoot = 0`, which we do not take.

## Kel'Thuzad

Taken. His plan is data for Naxxramas (map 533: `RaidEncounterData_NAXX.cpp`, `RaidMechanics_Naxx.cpp`, the `kFights` row in
`RaidFightScript.h`), on new rule fields that are off unless a plan sets them (`LeadAway`, `allTanks`, `burstTank`, `rangedNearFirst`,
`noTankWholeFight`, `FaceAway::maxTurnDeg` / `knockback`, `TankSpot::fetchMax` ... `endAfterAdds`, `Stand::endAfterEnemy` /
`fightTolerance`, the `Fight` fields after `campReach`). There is no per-raid switch in the module; Naxxramas is closed on Everlake
(unreleased raids closed), so the plan cannot run there. Most of the `RaidBrain.cpp` change is driven by those fields; a few edits to the shared tank and move code (`HandedOffTo`,
`FetchesAdd`, `TankSpotFor`, `DecideMove`) apply to every raid plan and were not checked one by one.

## Shared with the bot-tactics work

Files this PR changes that PR #200 / `claude/quest-tactics` also change: `Api/PlayerbotAPI.cpp`, `Bot/BotAI.h`, `Bot/BotChatModel.cpp`,
`Bot/BotCommandParser.cpp`, `Bot/BotSnapshot.h`, `Bot/BotSnapshotBuilder.cpp`, `Bot/BotSnapshotView.{h,cpp}`,
`Bot/Dungeon/DungeonScript.{h,cpp}`, `Bot/Raid/*` (RaidAdvice, RaidBrain, RaidEncounterData_NAXX, RaidEncounters.{h,cpp},
RaidFightScript.{h,cpp}, RaidMechanics_Naxx, RaidOrder.h), `Bot/States/MaintainHelpers.h`, `Bot/States/State_Idle.cpp`,
`Bot/States/State_InCombat.cpp`, `Commands/cs_playerbot_v2.cpp`, `Fleet/BotQueueFiller.cpp`, `Group/GroupSnapshot.h`,
`Group/GroupSnapshotBuilder.cpp`, `PlayerbotV2.cpp`, `Services.cpp`, `Util/ConfigReader.{h,cpp}`, `conf/playerbot.conf.dist`,
`sql/playerbot_v2/README.md`. Of its next work: `Fleet/BotSetupPipeline.cpp` (gather tools, recipes, lockpicking, Thieves' Tools).

Likely clashes: **gather tools** (`BotSetupPipeline.cpp`, `AmbientRules.cpp` craft stations, `TownErrand*.h`) and **battlegrounds**
(`PlayerbotV2.cpp` BG invite state, `Fleet/BotQueueFiller.cpp`).

## Config defaults

No existing default changed. New: `Playerbot.Names.Surnames = 1`, `Playerbot.Names.SurnameCompoundChance = 0.5`,
`Playerbot.World.Town.Linger{Bank,Ah,Craft}{Min,Max}Sec`, `CraftCast = 1`, `CraftSound.*`, `CraftSoundBeatMs`, `Fixture.*`,
`Playerbot.Dungeon.FinderGoodbye = 1`, `PlayerbotV2.Threat.PartyPullDelayMs = 2000`. `Playerbot.Hire.Mode = 0`, ChatModel / Bridge
stay off; nothing here touches `World.Pvp.Enable` or `Guilds.Enabled`.

## Checked

- Every file Karrz changed where ours equalled 0.1.39.1 is his 0.1.40 file; every other one was compared with a histogram
  `git merge-file` of the same three versions (identical except the conflicts resolved above), and our own delta checked present.
- `clang++ -fsyntax-only -Wall -Wextra` (no PCH, macOS clang) on the 76 changed or new `.cpp` files of the module and `Player.cpp`:
  clean, including `PlayerbotV2Scripts.cpp` with and without `PLAYERBOT_V2_HIRE`.
- **Not done:** a build and link (CI is the first), the migrations on a database, bots in game (names, routes, keyed doors, gather
  tools, BG no-shows, hired bots with the hooks).
- The new routes for Shaper's Terrace, Blackmaw Hold and Alcaz Prison follow live's layouts that Karrz's world SQL brings (in the core
  release, not here): merge them together, or the bots walk routes for spawns and doors that are not there yet.
