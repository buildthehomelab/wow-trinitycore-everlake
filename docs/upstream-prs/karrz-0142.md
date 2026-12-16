# Karrz ForeverCore 0.1.42 / 0.1.42.1 (forever-bots da0b263600)

Merged as git history, in two steps:

1. `git merge -s ours c34ff4b395`: records Karrz 0.1.38-0.1.41.x as merged **without taking any of it**. That range was
   ported by hand in #224, #225, #226 and #228-#232 (see `karrz-0141-*.md`). What was left out there on purpose stays
   out: pet owner-stat scaling, the hunter AP shares, the 258 SQL files, `classic_go_shapers_archival_panel`, and so on.
2. `git merge karrz/forever-bots`: brings in only what came after. That is 0.1.42 core (eadc3630c6), 0.1.42 bots
   (bf03d9f775), 0.1.42.1 (fb61a0b14a, the Barrow Deeps entrances), the macOS build fix (#543) and three bot commits
   (group disband, Transaction.h, CJK chat filter).

That gave 54 conflicts (37 content, 11 add/add, 6 modify/delete).

## Changed on the way in (Everlake)

- **Bot migrations, renumbered.** Karrz's `0075_forever_bot_creator` is our 0094, so it was dropped. His new
  `0076_bot_won_item`, `0080` and `0081_world_bots_off_gm_island(_again)` are our **0095, 0096 and 0097**.
- **hotfix_data ids.** All new Karrz hotfix files used ids in the 21xxxxx blocks, which overlap our own live-push blocks
  (2115000-2119962). `2026_12_10_61` even deleted ids 2119000-2119999, which held our 12-07 and 71346 rows. Every
  21xxxxx id in the new files was moved up by 2000000, to 41xxxxx. The data rows are unchanged.
- **Pet health, live hotfix of 8 Dec.** "All Pet Health Scaling increased by 25%." Karrz's `Pet::FOREVER_PET_HEALTH_MOD`
  covers base health. Our stamina share (`HunterPetForever` / `WarlockPetForever` `HealthPerStamina`) is raised
  2.0 -> 2.5, because Karrz's version of that sits in his pet scaling script, which we do not use.
- **Legacy reset.** Karrz's live flow is used: menu 4461 option 97000001, `character_classic_legacy_reset`, 10 gold
  more each time. We keep the "nothing to reset" error, the Talented point check, the free reset with
  NoResetTalentsCost, and the respec achievement counters.
  `characters/2026_12_16_00` copies the old `character_legacy_reset` prices across.
  `world/2026_12_11_01_world_everlake_legacy_reset_old_options` removes our old per-menu options first. Without it,
  Karrz's insert on menu 4461 would fail on the primary key.
- **Fishing.** Karrz 0.1.42 adds his own bot fishing, under the same names as our place-tactics fishing. Ours is now
  `FishingTripState` / `snap.fishing_trip` / `idle:fishing_trip`. His `FishingBlock` reports "busy" while a bot is
  on one of our trips.
- **Tests.** Karrz tests we never carried stay deleted. The module-only list names only files that exist.

## Resolution notes per area

### Bots (PlayerbotV2)
# g1 notes: PlayerbotV2 bot module (66 files)

Method: no hand-picking of whole files. Each file was re-merged three-way with a NEWER base than the real merge base:
Karrz PR #538 head 2ed2b1f465 (= Karrz 0.1.41 d997ff5b6f + ForeverBot Creator; c34ff4b395 does not touch PlayerbotV2).
Ours = that base + our Everlake work; theirs = that base + 0.1.41.x/0.1.42 bot work. So ours-only changes stay, all new Karrz
work comes in, and the "same fix written twice" parts (0.1.41 port #224, Creator #538) cancel out. ruRU: base = d997 Locale_ruRU.lua
(Karrz renamed it to Locales/ruRU.lua; our arena strings kept). Then by-hand fixes below. Scratch: k0142/g1work/*.{base,ours,theirs,m}.

Clean with that base (ours deviations + Karrz new work both kept): all files not listed below, incl. every Creator/* file (Everlake
full-name rules + reservations kept, surname clear refused, Karrz's new profession choice in), SelfControl.h, SelfBotController.cpp,
AlcazPrison/BlackmawHold/ShapersTerrace (theirs + our migration-number comments), cs_playerbot_v2.cpp (our LazyKey-module .playerbot
lazy kept, our .bot surname text kept), conf (Creator "migration 0094" kept; Everlake defaults kept), NOTICE (Polestar note in),
AddonControl.cpp (Creator professions fields in), BotCharacterFactory.cpp/.h (our requestedSurname full-name pick + Karrz professions).

Hand-resolved:
- ForeverBots.lua: menu size 10 items (our 3 arena entries + Karrz Style/Discord). 
- BotAI.h: both (our #232 give_ups_ + Karrz chase_leashed_).
- BotSnapshot.h / BotSnapshotBuilder.cpp: both (our tactics states + Karrz GuideView; BotPings.h + BotItemScorer.h includes).
- AmbientRules.cpp: our extra brace + Karrz's `!LiveIdle::Applies(s)` work-emote check.
- AuctionRules.cpp: Karrz AhLikeLive gear pricing, plus our vendor floor on min_bid (kept as Everlake rule).
- WorldBotSpawner.cpp: Karrz's macOS RSS code and include block (same fix as ours).
- LfgBotFill.cpp: both (Karrz StageOfflineBots + our guild dungeon nights) in the same anon namespace.

RISKY / CLASH: FISHING. Karrz 0.1.42 added his own fishing (BotSnapshot `FishingState fishing`, s.fishing(), idle:fishing,
idle:fishing_walk/_buy_pole, BotAI FishScan/FishSession). Ours (dbccdaaa57, place tactics, migration 0090) also had a
`FishingState` (Bot/World/FishingTactics.h), snapshot member `fishing`, and an `idle:fishing` rule with FishingGate/FishingFire
=> name clashes (type, member, functions, rule name). Kept both; ours renamed in my files:
  struct -> FishingTripState, snapshot member -> fishing_trip, rule -> idle:fishing_trip (FishingTripGate/FishingTripFire),
  State_Idle.cpp uses -> s.raw().fishing_trip. Karrz's FishingBlock returns "busy" when s.raw().fishing_trip.valid (no two systems
  on one bot). Karrz's `fishing` member/struct untouched.
NEEDED OUTSIDE MY FILES (build fails without):
  * src/modules/PlayerbotV2/Bot/World/FishingTactics.h: `struct FishingState` -> `struct FishingTripState` (also its reset()
    `*this = FishingTripState{}`; comment "Fill snap.fishing" -> snap.fishing_trip).
  * src/modules/PlayerbotV2/Bot/World/FishingTactics.cpp:770 `FishingState& out = snap.fishing;` -> `FishingTripState& out = snap.fishing_trip;`
    (grep the .cpp for any other `.fishing` on a snapshot).
  * src/modules/PlayerbotV2/Bot/BotSnapshotResetCheck.cpp: our lines `s.fishing.valid = true;` (~134) and
    `PB_RESET_CHECK(!s.fishing.valid, "fishing.valid");` (~299) -> s.fishing_trip.valid / "fishing_trip.valid". Karrz's lines
    (s.fishing.cast_spell / water) stay.
  * LazyKey: the merge re-adds Karrz's src/modules/PlayerbotV2/Combat/LazyKey.h, Session/LazyKey.cpp, Session/LazyKey.h and
    tests/game/ClassicLazyKey.cpp (status A). Ours removed them (#526, rotation lives in src/modules/LazyKey; our cs_playerbot_v2
    calls LazyKeyModule::). Karrz did not change them since 0.1.41. Delete them (git rm) or they may clash/duplicate.
Migrations (lead's message): kRequiredCharactersMigration stays 73; Creator kRequiredMigration 94. No code in my files checks
  Karrz's 76/80/81 by number (bot_won_item used by table name only in BotPopulationManager.cpp). Nothing changed for that.
Also semantic overlap kept, not removed: our #232 give-ups-per-mob and Karrz chase_leashed (different mechanisms, both active).

### Core
# notes-h2 (core game / database / common)

- MMapManager.h: combined. Ours SetWorldQueryNodes/worldQueryNodes (fork #69) + Karrz's closed-area API/closedAreas (both have .cpp bodies already).
- ClassicAutoShot.h: combined. Karrz's HasWindup + wand comment, ours WindupFor (haste) + IsWindupDone(windupMs) + RetryMs helpers.
- Unit.cpp: one hunk: kept our StartClassicAutoShotRetry and took Karrz's IsClassicAutoShotWindupDone(uint32 spellId) (matches Unit.h, Spell.cpp).
  Multiplicative UpdateSpeed checked identical to ours. Karrz's FindLoadingGuardianPet (GetGuardianPet/SetMinion) came in clean; it is the Unit-level
  check, not a duplicate of Player::GetLoadingPet.
  Wand wind-up exists twice in _UpdateAutoRepeatSpell / turn-on (Karrz: wand 5019 through IsClassicAutoShotWindupDone, haste-scaled; ours
  forever-bugs #408: classicWand = wand + Throw, unscaled 500 ms, ranged timer >= 500). Both run for a wand; the stricter wins (500 ms). Left as is
  (auto-merged, harmless); could be folded later.
- Pet.cpp: SavePetToDB not-current-pet guard = same fix both sides -> Karrz's text, once. Happiness: Karrz's IsHappinessOn + our bot comment.
- Pet.h: ours (no ScalingSpells enum / RecalculateOwnerScalingAuras: owner-stat scaling stays out) + Karrz's FOREVER_PET_HEALTH_MOD (Pet.cpp
  InitStatsForLevel uses it for the 8 Dec +25% base health hotfix).
- Player.cpp pets: Player::GetLoadingPet kept (member, Player.h) but with Karrz's stricter test (guid.IsPet, owner guid); Karrz's static
  GetPetForCleanup = GetPet() then GetLoadingPet(). RemovePet(nullptr) does that lookup ONCE (our comment kept); our two asserts-as-logs stay
  (RemovePet ours, SavePetToDB Karrz's text). Karrz's IsLoading/IsInWorld guard, cancel-previous-load in LoadPetFromDB, !m_removed in callback
  came in clean. Login resummon: Karrz's flight check (ParkPetForTravel) + our ResummonBattlePetTemporaryUnSummonedIfAny. Taxi start: Karrz's
  ParkPetForTravel (superset of our UnsummonPetTemporaryIfAny).
- Legacy reset (Player.cpp/.h, SkillHandler.cpp): both sides had a full implementation. Took KARRZ's (live flow: menu 4461 option 97000001,
  SPEC_RESET_LEGACY, ResetClassicLegacyTrees, 10g then +10g, character_classic_legacy_reset via prepared statements + login query).
  Kept from ours: GetClassicLegacyTraitConfig, CanResetClassicLegacyPerks (nothing-to-reset error / Talented point-deficit notice, checked in the
  gossip TalentMaster branch and in HandleConfirmRespecWipe before charging), NoResetTalentsCost = free (price kept), respec criteria.
  Removed ours: SPEC_RESET_CLASSIC_LEGACY_PERKS, ResetClassicLegacyPerks, uint64 cost fn, _classicLegacyReset* members, the PQuery load from
  character_legacy_reset, the OptionNpc None gossip branch. PrepareGossipMenu hides legacy-range options that are not OptionNpc TalentMaster, so
  our old rows (97000000 + menu, sql/custom/world 2026_11_17_46) never show and can't take box money.
- CharacterHandler.cpp: ours (int32 cast of ChrModelID, clang -Wsign-compare fix 58ca2ae791).
- World.h/.cpp: Transmog.IgnoreLevelRequirement taken; Classic.PetGearScaling dropped (owner-stat pet scaling stays out, no users).
  Classic.ForeverCreatureHealth default true (Karrz 0.1.42 live mob health) + Classic.ForeverKillXp default true (ours 626086abdf) - both changes
  kept. NavMeshQueryNodes (ours) + LoadMMapClosedAreas (Karrz) both called. Enums: no dup names; every bool/int/float/rate enum has a loader row.
- CharacterDatabase.cpp: ours account achievements SELECT (deleteInfos_Account, 2 params; our .h has no CHAR_INS_ACCOUNT_FORMER_*) + Karrz's 3
  CLASSIC_LEGACY_RESET statements. Checked: every PrepareStatement id is in the .h enum once, every enum id prepared, every CHAR_* used in
  game/scripts exists.

## Needed outside my files
- SQL (characters): copy old rows: INSERT IGNORE INTO character_classic_legacy_reset (guid,cost,time) SELECT guid, LEAST(cost,4294967295), time
  FROM character_legacy_reset; (then the old table can be dropped later).
- SQL (world): DELETE FROM gossip_menu_option WHERE GossipOptionID BETWEEN 97000000 AND 97999999 AND GossipOptionID <> 97000001; plus their
  locale rows (cosmetic: the core already hides them). Must sort after 2026_12_11_03.
- spell_pet.cpp (UU, not mine): must not use Pet::SPELL_FOREVER_*_PET_SCALING / RecalculateOwnerScalingAuras (not declared in our Pet.h);
  Karrz's +25% pet "health scaling" part of the 8 Dec hotfix should go into our classic_hunter_pet_scaling.cpp / classic_warlock_pet_scaling.cpp
  (Pet::FOREVER_PET_HEALTH_MOD is available).
- worldserver.conf.dist: Classic.ForeverCreatureHealth = 1 (Karrz) and ForeverKillXp = 1 (ours); no Classic.PetGearScaling block.

### Scripts
# h3: script conflicts (Karrz 0.1.42 merge)

All 9 files: no conflict markers left. Nothing staged (no git add).

| File | Took | Why |
|---|---|---|
| classic_script_loader.cpp | combined | Karrz's new `AddSC_classic_forever_powering_the_pylons` declared + called; Karrz's second `AddSC_classic_rogue_dead_drop` dropped (ours already registers it at the end of the list). |
| instances/dire_maul/classic_instance_dire_maul.cpp | theirs x5 | Same null-victim fix as our #228 (ForeverCore #541); Karrz's text so later merges are clean. |
| world/classic_go_scripts.cpp | combined | Campfire rest: our unconditional re-cast at expiry (forever-bugs #115, crafting keeps the rest) instead of Karrz's `IsSitState()` gate, plus Karrz's Boosted Rest quest credit (99582) and the new `AfterApply` (98289 "Sit near the campfire"). |
| world/classic_spell_scripts.cpp | combined | Touch of the Grave CheckProc: Karrz's structure + his new NOT_AN_ATTACK check, ending in our `ClassicTouchOfTheGraveProcAllowed` (already has the 1 Dec root/CC check, plus no ticks / damage-component rule), so the root/CC check is not done twice. Both new scripts kept: ours `classic_spell_item_forge_delivery_receipt` and Karrz's `classic_spell_gen_permanent_feign_death_stun`, both registered. Karrz's new `classic_spell_capital_world_buff` (9 Dec hotfix) auto-merged in. |
| talents/classic_rogue_abilities.cpp | theirs | Preparation/Shank: Karrz's port of our fix (comment only). Quick Getaway: both sides had a `classic_spell_rog_sap_quick_getaway` class (ours 992c145da4 by talent rank, Karrz's from the talent's effect 1 amount) -> duplicate class + duplicate registration. Kept Karrz's, removed ours and its now-unused `GetClassicTalentRank` helper. Same script name, same Sap ranks, so our SQL binding still fits. |
| talents/classic_talents_mage_shaman.cpp | theirs x2 | Enum order + Karrz's new `classic_spell_mage_clearcasting` (Clearcasting kept under Missile Barrage) and his Arcane Missiles comment. Karrz's Maelstrom Weapon buff per-rank damage (7 Dec) auto-merged in. |
| talents/classic_talents_priest_paladin.cpp | theirs | Sanctified Judgement / Benediction: Karrz's port of our 6b9dfa4c, only the comment differed. |
| talents/classic_talents_warrior_rogue_hunter.cpp | combined | Enum: took OURS (empty) because `SPELL_ROGUE_REMORSELESS` is already in our enum further down (Karrz's line would be a duplicate enumerator). Quietus comment: theirs (empty). Hawk: our `classic_npc_hun_summoned_hawk` stays (decision of the 0.1.41 port); Karrz's chase fix for his `classic_npc_hunter_hawk` ported into ours: when the hawk keeps its victim and is not chasing, `MoveChase(victim)` (JustAppeared had set it to follow the hunter). |
| Spells/spell_pet.cpp | ours | Karrz's `spell_forever_pet_scaling` (owner-stat pet scaling) left out on purpose (ours via 415429/416189). |

Loader check after the merge: every `AddSC_*` declared once, called once, and defined in a .cpp in the tree (incl. Karrz's new
forever_raids (Hyjal Summit / Barrow Deeps), mor_grayhoof, jarien_and_sothos, powering_the_pylons). `AddSC_classic_spells_priest`
is called from `AddSC_classic_talents_priest_paladin`, not the loader (as before).

Outside my files / for the lead:
- Mage: our `Player::IsAffectedBySpellmod` block (6adc0c7100: Clearcasting mod not applied to Arcane Missiles while Missile
  Barrage 400589 is up) and Karrz's new `classic_spell_mage_clearcasting` CheckProc do the same thing. No double effect (with ours,
  Clearcasting is never in the cast's applied mods, so Karrz's check just passes), but redundant; either can go later. Karrz's needs
  its spell_script_names row (data side).
- Pet health 8 Dec "All Pet Health Scaling increased by 25%": Karrz applies it only inside `spell_forever_pet_scaling`, which we
  leave out. Our scaling uses `HealthPerStamina = 2.0f` in `src/server/game/Entities/Pet/HunterPetForever.h` and
  `WarlockPetForever.h`; for live parity that would be 2.5 (check tests/ that pin 2.0). The base-health part (`Pet::FOREVER_PET_HEALTH_MOD`
  in Pet.h/Pet.cpp) is in another helper's files.
- World buffs: Karrz's `classic_spell_capital_world_buff` (+ sql 2026_12_10_30) makes 16609/460939/22888 casts outside capitals buff
  nobody (live 9 Dec hotfix). Our town heralds/criers (Crossroads, Razor Hill, Goldshire, Lakeshire, Sentinel Hill;
  2026_11_19_86) will then buff nobody; our timed world buffs use AddAura and are not affected. docs/everlake-changes.md's
  "Town heralds" section needs an update (or drop the heralds).
- Hawk: no SQL in the worktree names `classic_npc_hunter_hawk`; 264850 stays bound to ours (2026_11_26_40).
- Rogue Quick Getaway: SQL 2026_12_06_92 (talent proc row) and 2026_12_07_14 (Sap script binding) both fit Karrz's script.
