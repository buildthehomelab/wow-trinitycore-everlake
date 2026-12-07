# Karrz 0.1.41: core and scripts

From Karrz1/ForeverCore `forever` 0.1.41 (squash `0b3aaea353`). This is the part outside `sql/custom/world`,
`sql/custom/hotfixes` and the bot module. Karrz's 0.1.40 -> 0.1.41 diff (`fed11fd515..0b3aaea353`) was applied 3-way onto
`everlake` `36bcdedf27`, then checked file by file against ours. Also taken:
- `5f897b8068`: `cs_go` includes `Map.h`.
- Karrz's open PRs #528, #530, #519 and #522 (the parts that fit #522 are listed below).

As in 0.1.40, Karrz's tree is not merged. Where his file and ours fixed the same thing in different ways, ours stays. The
December hotfixes (core #222, #223) were ported before this and are not repeated here.

## Taken

Network, database and login
- `UpdateFetcher`: an applied update whose only edit is in comments is not re-applied.
- `WorldSocket`: the region group defaults to 8 (`Network.EnterEncryptedModeRegionGroup`).
- Guild packet field width. `Appender` fix. The `RealmLoopback` test.
- bnetserver: an optional login session log, `Logger.session.login`, off by default (#528).

Player and world
- Script hooks: chat, loot money, mail, trade, taxi, group, quest and others (`ScriptMgr`).
- `Loot.JunkToGold`: off by default. When on, it sells grey items on loot, and `Loot.JunkToGold.Message` reports the sale.
- `Instance.MaxPlayers` and `InstanceMap::GetPlayerCapacity()`: a server cap on players per instance. The default 0 keeps the
  map's own size. `InstanceGroupCap` in the bots module still reads `GetMaxPlayers()`.
- `Map::CannotEnter`: a loading player or a bot is not refused because an encounter is in progress. Ours has no raid-only gate.
- Day cycle uses local game time (`GetLocalGameTime`, `UpdateDayCycle`).
- Exploration XP fix. The `Formulas` XP clamp.
- Swim mounts. Language rows with Availability 0. Library books.
- Near teleport is saved at the right spot in `SaveToDB`.
- Lava ticks every 2 s, as on live and classic (#530).
- `MinPetitionSigns` max 9. `Classic.StackResourceTracking` (0).
- Crit damage versus creature type (`SPELL_AURA_MOD_CRIT_DAMAGE_PCT_VERSUS`) and Karrz's versus proc exclusions.
- Priest heal downrank factor (EV-0243).
- `IsSwimmingOrSubmerged`.
- Loot money hook in our `TakeLootMoney` loop.
- Spell fixes:
  - Explosive Trap rank 3 target.
  - Eskhandar's Rake.
  - Demoralizing Roar.
  - Permanent Feign Death 460742.
- Chat, group, mail, misc, movement, quest, spell, taxi and trade handler fixes.
- `GameEventMgr` fix.

Pets and movement
- Safe pet loading:
  - The pet is added to the map only at the end of its load callback.
  - A load that was superseded, or whose owner, map or pet went away, is dropped and the pet deleted.
  - Saved health and mana are restored after the pet is dressed.
  - Focus is filled.
  - `SavePetToDB` does nothing while the pet is loading.
  - `RemovePet` does not queue a loading pet for removal.
  - Leaving visibility parks the pet instead of dismissing it.
  - Ours had its own `healthChangeWhileLoading` restore, which this replaces.
- Hawk (Summon Hawk):
  - Armor is 30% of the owner's armor, as `bonus_armor`, on top of ours.
  - Attack power and damage are merged into our hunter pet branches.
  - Crit and hit.
  - `UiRangedHitModifier`: the update field Karrz repurposed from `PetSpellPower`, so `SetPetSpellPower` is removed.
  - The hawk enums in `TemporarySummon.h`.
- Pet `addSpell`: a passive with a `TARGET_UNIT_PET` effect is added as an aura.
- `FollowMovementGenerator` (#478) and the matching chase, spline and generic movement changes.

Scripts and commands
- Summon Hawk:
  - Ours (`classic_npc_hun_summoned_hawk`) stays.
  - Karrz's live target rules are merged in. A target is fightable only if `IsGoodTarget` passes and it is within 60 yd. The
    hawk takes the owner's target, or else the nearest enemy in combat.
  - Also merged: `SendIdleHawksAt`, the Summon Hawk after-cast, the assault, and the hawk's Focused Fire and Unleashed Fury
    damage.
- Talents and abilities:
  - Templar's Bulwark, next to our Lay on Hands drain.
  - Blizzard arcane concentration, next to our armor chill.
  - Skysight 1271953.
- Dungeons and quests:
  - Crystal Catalyst.
  - Stockade (Hamhock).
  - Gnomeregan and Thermaplugg.
  - Excavation Site.
  - Battle of Darrowshire (Eastern Plaguelands).
  - Archaedas, Scholomance, AQ40 and Zul'Gurub fixes.
  - Stormwind Rendezvous. `classic_go_scripts`.
- City of Dalaran: live timers and the Bounding Mana hit.
- Blackmaw Hold: Karrz's debug log, using `Trinity::StringFormat` instead of `fmt::format`.
- Commands: `.go` (plus `5f897b8068`), `.debug` and `.learn`.
- `versus_groups.py`: Furbolg.

PR #519: the Champions' Hall and Hall of Legends entrance teleports (2527, 2532) are removed. On live these halls are part of the
world map and the client has no such triggers. The exits stay.

PR #522, the parts that fit our data:
- The 21 blue portal objects (1100001) from our `2026_10_13_40` are removed. They render doubled next to the client's own
  portal. Sunken Temple and Dire Maul 2 and 6 stay.
- Dire Maul 2 and 6 portals are turned 90 degrees.
- Portals on the Krol'dok Stronghold entrance and exit. Our areatrigger spawns 32 and 33 are at the same spot as his.
- Stratholme front exits 6210 and 6211 get flat trigger discs: areatrigger 330 and 331, spawns 40 and 41. The main gate landings
  1102216 and 1102217 move out of those discs.
- City of Dalaran:
  - A sewer exit disc: areatrigger 332, spawn 42.
  - The sewer landing 1104130 moves from our INFERRED spot to the in-game point. `CodSewerLanding` in the C++ is moved with it.
  - The exit landing 1104131 moves off the grate.

## Changed

- `CannotEnter` keeps our check, which has no `IsRaid()` gate. Karrz's bot and loading exceptions are added to it.
- `Guardian::UpdateArmor` is ours plus the hawk's armor share, still floored at 0.
- `SpellMgr`: both sides are kept. That is ours (crate bundles, no-threat, Judgement of Command) and his (versus proc exclusions
  and the spell fixes above).
- #522 SQL is made re-runnable (a DELETE before each INSERT). The `areatrigger_create_properties` rows use our full column list.

## Left out

- Karrz's owner-stat pet scaling. This covers `Classic.PetGearScaling`, the `PET_SCALING_*` options, `spell_forever_pet_scaling`,
  `RecalculateOwnerScalingAuras`, the `ScalingSpells` enum, the scaling diagnostics, and the stat-buff and expertise blocks.
  Ours already scales pets with `classic_hunter_pet_scaling.cpp` and `classic_warlock_pet_scaling.cpp`, bound to 415429 and
  416189.
- `LoadForeverSpellApShares` and the `forever_spell_ap_share` table: ours is `ClassicHunterApShare.h`.
- `RegenerateAll` pet scaling, `ClassicManaRegen`, `m_manaRegenInterrupted`, and his duplicate MP5 block. Ours has the MP5 block.
- `account_former_character_achievement` (Legacy former achievements): ours counts deleted characters through
  `deleteInfos_Account`.
- The `MySQLConnection` lost-transaction retry: ours (`561b738989`) has it.
- The `Item` and `ItemTemplate` changes: `GetClassicCasterPower` is ours already.
- `m_MirrorTimerFlagsLast`: ours removed it.
- Shaper's Terrace per-boss scripts: we keep our own design, as decided in 0.1.40.
- Our Ghostly Strike, Hemorrhage, Quick Getaway, Touch of the Grave and Legacy of Valor stay. So do our `zulgurub` edge and the
  script loader.
- `tests/game/ClassicPartyTalk.cpp` and `ClassicVersusBonus.cpp`, and the bot tests in `tests/CMakeLists.txt`.
- The bot module.
- Parts of #522 that were not taken:
  - Blackmaw Hold and Alcaz Prison portals: they sit on his areatrigger spawns 34 and 36, which our data does not have.
  - The Shaper's Terrace exit move: spawn 39 and create properties 329 are his, not ours.
  - Making the Sewer Grate a plain door with an entrance trigger 333. That drops our key check (Dalaran Sewer Key, group
    within 40 yd), so the grate keeps its script.

## For the data PR

These files are in this PR. Do not port Karrz's files again (his file in brackets):
- `2026_12_07_01_world_karrz_templars_bulwark.sql` (`2026_11_30_60`).
- `2026_12_07_02_world_karrz_blizzard_arcane_concentration.sql` (`2026_12_02_11`).
- `2026_12_07_03_world_karrz_stockade_hamhock.sql` (`2026_12_05_50`).
- `2026_12_07_04_world_karrz_battle_of_darrowshire.sql` (`2026_12_01_92`, from the karrz/forever-bots branch).
- `2026_12_07_05_world_karrz_crystal_catalyst_script.sql`: only the `spell_script_names` binding for 1287557 from
  `2026_12_03_44`. Its `smart_scripts` part goes with the data port of `2026_12_03_40`.
- `2026_12_07_06_world_karrz_champions_hall_entrances.sql` (#519, `2026_12_05_03`).
- `2026_12_07_07_world_karrz_dungeon_portals.sql` (#522, `2026_12_05_05`..`17`).

Do not take:
- `2026_11_29_70_world_forever_pet_scaling.sql`. It deletes our `spell_script_names` for 415429 and 416189, and binds
  `spell_forever_pet_scaling`, which does not exist here.
- `forever_spell_ap_share` SQL: nothing loads it.
- `account_former_character_achievement` SQL: not used.

## Checked

- `clang++ -std=c++20 -fsyntax-only` (no PCH, `DT_VIRTUAL_QUERYFILTER`) on 68 of the 69 changed `.cpp` files: clean. This includes
  `WorldSocket.cpp` and the bnetserver files with their include dirs.
- `tests/common/RealmLoopback.cpp` was not checked: Catch2 is fetched at build time.
- **Not done:** a full build and link, the unit tests (this PR's CI), a worldserver start, and anything in game. Things to look
  at in game:
  - A hunter pet across a login, a map change, and a quick dismiss and resummon (the safe loading).
  - Summon Hawk targets.
  - The Stratholme front exits.
  - The City of Dalaran sewer exit and landing.
  - That the doubled portals are gone.
