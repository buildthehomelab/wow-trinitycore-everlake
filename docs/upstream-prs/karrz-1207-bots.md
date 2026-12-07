# Karrz1/ForeverCore open bot PRs, 2026-12-07

Four open Karrz1/ForeverCore pull requests (five numbers) taken as three-way patches onto `everlake` at `dddfc90471`, after our
0.1.41 bot port (`karrz-0141-bots.md`). None of them is merged upstream yet; each was taken at the head named below.

| PR | Author | Head | Base | Taken |
|----|--------|------|------|-------|
| #525 LazyKey: the one-button rotation as an optional module (`.lazy`) | jabartik | `42bde947c7` | `forever` 0.1.41 (`0b3aaea353`) | yes |
| #535 LazyKey: a rotation for every Wowhead Forever talent build | jabartik | `017f737b8c` (stacked on #525) | `forever` | yes, its two commits on top of #525 |
| #526 PlayerbotV2: the lazy-key rotations move to the LazyKey module | jabartik | `a6c6127eb4` | `forever-bots` 0.1.41 (`d997ff5b6f`) | yes |
| #534 PlayerbotV2: world-boss response | OxideGer | `0d5ad2a7e6` | `forever-bots` (`c34ff4b395`) | yes, off by default |
| #538 PlayerbotV2: ForeverBot Creator | OxideGer | `2ed2b1f465` (3 commits) | `forever-bots` (`c34ff4b395`) | yes, off by default, with Everlake name rules |

Order applied: #525, #535, #526 (it deletes the rotation from the module and needs #525's), #534, #538. Our lazy-key files
(`Combat/LazyKey.h`, `Combat/LazyLock.h`, `Session/LazyKey.*`, `Session/LazyLock.*`) were byte-for-byte his 0.1.41 ones, so #526's
deletions applied as they are.

## LazyKey (#525, #535, #526)

- New module `src/modules/LazyKey` (`lazy-key` library, `AddSC_lazy_key`): `.lazy [dps|tank|heal]` for players, its add-on
  (`Addon/LazyKey`), `conf/lazy_key.conf.dist` with `LazyKey.Enable = 0` (Karrz's default, kept). Built whenever Playerbot V2 is
  (`BUILD_LAZY_KEY` defaults to `BUILD_PLAYERBOT_V2`), so CI needs no new flag. Modules are added in folder order, so `lazy-key`
  exists before PlayerbotV2's CMake checks for it.
- #535: per-class rotations for every Wowhead Forever guide build (`LazyKeyDruid.h` ... `LazyKeyWarrior.h`, `LazyKeyHeal.h`,
  `LazyKeyCommon.h`), Auto Shot / wand / swing start, GCD wait, can't-afford fallback, highest rank, no debuff twice.
- #526: Playerbot V2's copies of the rotation are gone; `.playerbot lazy [dps|tank|heal]` and the ForeverBots add-on's three lazy keys
  stay and call the module (`LazyKeyModule::LazyKeyPress` / `LazyLockPress`). `.playerbot lazy` is not gated by `LazyKey.Enable`.
  Its log moved from `playerbot.v2` `[lazykey]` to the `module.lazykey` logger (`Logger.module.lazykey=2,Server` to see it).
- **Changed for Everlake: RBAC id.** His `RBAC_PERM_COMMAND_LAZY = 1005` is our `.profession` (1006 is `.rbank`), so `.lazy` is
  **1007**. His `sql/custom/auth/2026_12_03_00_auth_command_lazy.sql` became `sql/custom/auth/2026_12_07_90_auth_command_lazy.sql`
  (1007 linked to role 195 Player; DELETE then INSERT, re-runnable). It does nothing for players until `LazyKey.Enable = 1`.
- Root `NOTICE.md`: his paragraph does not fit our notice (our root notice is the bot module's, not his core tree's), so a short
  entry for the LazyKey module was added at the end instead, crediting Karrz's rules and jabartik's move.

## World-boss response (#534)

`Fleet/WorldBossResponse.h` (pure rules), `Fleet/WorldBossResponder.*` (world thread: scans the open-world `isWorldBoss()` spawns,
publishes `CoordSignal::WorldBossSpotted`, steps events, writes orders), `Bot/States/Rules/WorldBossRules.cpp` (`idle:world_boss`:
gather at an assembly point, then tanks, melee, ranged and healers by role), `.playerbot worldboss status|start|stop` (GM),
`docs/playerbot/WORLD_BOSS_RESPONSE.md`. A drafted bot is "reserved" (`Pool::Verdict::Reserved`): no filler, spawner pass or other
boss takes it until the event ends; its raid group is disbanded after.

- **Off by default here**: `Playerbot.WorldBoss.Enable = 0` in the conf and as the code default (his PR has 1). It is not in Karrz's
  release yet, and on a live realm 20 bots per faction on Azuregos or Kazzak would take kills from players. Our own
  `0086_world_boss_tactics.sql` rows (bots of 58+ wait nearby and join once players fight) already cover world bosses; with both on,
  the two would steer the same bots. Try it on the PTR before turning it on.
- **Conflict, `Fleet/BotGroupBuilder.cpp`**: ours checks the free rule after the faction/level filters and counts why bots were not
  taken (the arena log); his replaced `CheckFreeBot` with `FreeFactsOf` + `CheckDraftableForWorldBoss` and the distance filter. His
  check went into our position (still counted in `why.not_free`); the nearest-first sort sits after our arena log and before our role
  pick (`Fleet::PickGroupRoles`, a stable pick, so nearer bots win among equals); our arena "full team or none" block stays before his
  `min_required` check in `BuildGroup`.

## ForeverBot Creator (#538)

Players make a permanent companion (`.bot create <name> <race> <class> <role> <gender> [--surname "Text"] [--spec word]
[--look n,n,...]`), check a name (`.bot namecheck`), and rename, re-surname and restyle their own offline companions (`.bot rename`,
`.bot surname`, `.bot appearance`, `.bot randomize`); GMs get `.playerbot creator inspect|audit|stats|reload|transfer`. One service
(`Creator/BotCreatorService`) behind the commands and the ForeverBots add-on's `CREATOR_*` messages. Also: `BotNamePool::Release`
only re-queues a name it handed out (fixes a pool name being pushed twice), `HireHooks::IsHired`, `BotSessionMgr::LoginBot` refuses a
companion whose Creator write is still in flight, `BotCharacterFactory::Create(..., CreateOptions)` (chosen look, typed name never
bound to the pool, an async commit with a callback), and a core part for the add-on's exact 3D preview (`Handlers/PrivateDbRecords.h`,
`HotfixHandler.cpp`).

**Off by default** (`Playerbot.Creator.Enable = 0`, his default), and off whatever the config says until migration 0094 is applied.

### Migration (renumbered)

| Karrz (#538) | Ours | What |
|--------------|------|------|
| 0075 | **0094** | `playerbot_v2_creator_cooldown`, `playerbot_v2_creator_audit` (characters DB). `CREATE TABLE IF NOT EXISTS`, re-runnable |

`Creator::kRequiredMigration` is 94; the file header, `Creator/README.md`, `Creator/docs/*` and the conf follow. Listed in
`sql/playerbot_v2/README.md`. `kRequiredCharactersMigration` is unchanged (the module still starts without 0094; only the Creator
stays off).

### Checked for safety, and changed for Everlake

What it does right: the caller is always the session the command or add-on frame came on (no account in the payload); a target
companion is looked up among the caller's own and re-checked by GUID (owner account, owner character, a persistent pool-account
companion, not a Group Finder loan, not hired unless `AllowHiredCustomization`); renames and looks only while the companion is
offline and no write for it is pending; names through `normalizePlayerName`, `ObjectMgr::CheckPlayerName`, `IsReservedName`, the
character cache and `CHAR_SEL_CHECK_NAME`; race, class, faction, role, spec and look from the realm's data, never from a client list;
writes are prepared statements in one transaction (`CHAR_UPD_NAME_BY_GUID`, `CHAR_UPD_CHAR_SURNAME`, the customization rows), the
audit escapes its values; a request limit, cooldowns and replay ids per account; the hired-bot rule (`MustHire`) is respected. New
characters go on bot pool accounts (`AcquireSlot`) like every other companion: no player account or character is touched.

Changed (`Creator/BotCreatorService.cpp`, `FullNameAvailable`): Everlake names are unique by **full name** and must not be one a
player holds in the name reservations of any realm. His service only checked the first name:
- `.bot create` with a surname: refused (`NAME_UNAVAILABLE`) when that full name is taken or reserved. Our factory would otherwise
  quietly give the companion another surname. Without a surname the factory picks a free one as for every bot.
- `.bot rename`: the new name with the companion's surname must be free and not reserved.
- `.bot surname`: the companion's name with the new surname must be free and not reserved. `clear` (and the add-on's empty surname)
  is refused: every pool-account bot gets a surname back at the next start-up (`RenameBotsHoldingReservedNames`), so a cleared one
  would not last; the usage line and comment say so.
- `BotCharacterFactory::Create`: his new overload's surname parameter renamed to our `requestedSurname`, so our full-name selection
  (`FullNameFree` / `AcquireSurname`) runs for Creator companions too.

Still to know (not changed):
- His first-name check is stricter than our full-name rule: no companion may take a first name any character has.
- A player who may claim a companion's full name still gets it through our reservation yield hook, which swaps the companion's
  surname, as for any bot.
- `CREATOR_OPTIONS_REQ` and `CREATOR_PREVIEW_REQ` are not under the request limit (only `Playerbot.Creator.Enable` and
  `Addon.Enable` gate them). Each preview builds one hotfix push (up to about 66 rows) for the asking client only, and the core keeps
  that account's latest preview rows in memory (`PrivateDbRecords`, cleared on the next preview, never at logout). Record ids from
  1,900,000,000 up are answered from that per-account map first in `HandleDBQueryBulk`; no client file or our hotfix SQL uses ids that
  high.
- Costs are 0 by default. A refund for a failed write whose payer has gone offline is only logged (`RECOVERY_REQUIRED`).
- `MaxOwnedBots = 10` per account means up to 10 more characters on the pool accounts per player account.
- The add-on side of the Creator window (and its 3D preview) is not in #538; only the server messages are. Without a ForeverBots
  add-on that has the window, the commands are the way in.

## Left out

- Every test file (`tests/game/LazyKey*.cpp`, `LazyLock*.cpp`, `ClassicWorldBossResponse.cpp`, `ClassicBotCreatorRules.cpp`,
  `ClassicBotCustomizationRoll.cpp`) and #538's `tests/CMakeLists.txt` line: this fork carries its own tests only (as in the 0.1.41
  port). #526's deletions of `tests/game/ClassicLazyKey.cpp` / `ClassicLazyLock.cpp` do not apply (we never had them).
- Nothing else left out.

## Config defaults

New, all off: `LazyKey.Enable = 0`, `Playerbot.WorldBoss.Enable = 0` (1 upstream), `Playerbot.Creator.Enable = 0`. The other new keys
keep his values (`Playerbot.WorldBoss.*` sizes and radii, `Playerbot.Creator.*` limits, cooldowns, costs 0). No existing default
changed.

## Checked

- `clang++ -std=c++20 -fsyntax-only -Wall -Wextra -Wno-missing-field-initializers` (macOS clang, no PCH, the include list of the 0.1.41
  bot port plus `src/modules/LazyKey`), on all 23 changed or new `.cpp` files (LazyKey module, world-boss responder and rule, Creator,
  factory, name pool, group builder, `cs_playerbot_v2.cpp`, `AddonControl.cpp`, `HotfixHandler.cpp`, ...): no errors, no warnings.
- **Not done:** a build and link (CI is the first: CMake for the new `lazy-key` and `playerbot-v2-creator` libraries, gcc warnings as
  errors), migration 0094 and the auth SQL on a database, anything in game: `.lazy` and `.playerbot lazy` through the module, the new
  per-build rotations, a world-boss event, the Creator commands and add-on messages, the full-name checks added here.
