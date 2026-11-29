# Karrz 0.1.40: world data (quests, NPCs, fixes)

From Karrz1/ForeverCore 0.1.40 (`forever` `fed11fd515`), checked against the PTR world on 2026-11-29, done as for 0.1.39
(`karrz-0139-world-*.md`). The three Forever dungeons are a PR of their own (`karrz-0140-dungeons.md`), hotfixes another
(`karrz-0140-hotfixes.md`). 171 world files are new in 0.1.40 (plus 2 that differ from ours); auth and characters files are
the core part's.

Each file was run on an empty copy of our schema to see what it writes, and every key it writes was looked up on the PTR;
every UPDATE was run on a copy of the PTR rows it touches to see whether it still changes anything; every DELETE that is not
followed by an insert was counted on the PTR.

## Taken whole (71 files, Karrz's names)

Every statement only fills gaps, or changes rows from an old value, or is a fix to rows we share with Karrz:

- Live sniffs: `2026_11_21_32`, `_33`, `2026_11_22_13`, `_15`, `_16`, `_17`, `_18`, `2026_11_23_60` (spawns live has that we
  spawn nowhere, weapons, greetings, Russian turn-in texts), `2026_11_27_41` Riverglades from a live capture (272 spawns; it
  removes 62 of the zone's spawns that stood where live has none or has the same kind within 20 yards: all 62 are ours too).
- Quests and chains: `2026_11_22_34` Wetlands quests and markers, `_35` Spark of Freedom escort, `_39`, `2026_11_24_13`,
  `2026_11_26_13`, `2026_11_27_13` Questie chain fixes (guarded), `2026_11_22_60`, `_85`, `2026_11_23_12`, `2026_11_24_60`,
  `2026_11_25_11` (Skyborne Cat Form), `_56`, `2026_11_26_72`, `2026_11_27_61`, `2026_11_22_82` quest area triggers.
- NPCs and spawns: `2026_11_22_12` Deeprun Tram cars, `_30` Gelman Stonehand, `_32` Southshore assassins, `_33` incursion
  bosses (our 0.1.39 port's spawns), `_42`, `_55` stacked objects, `2026_11_23_23` Riverpaw and wendigo doubles, `_53` Bandarion
  Keep, `2026_11_24_20`, `_71` weather, `2026_11_25_52`, `_54`, `2026_11_27_70`, `2026_11_28_00`, `_02`, `2026_11_22_45`, `_46`,
  `_90`, `2026_11_27_71`, `_72`, `2026_11_23_21` (Ruul's bear form display), `2026_11_24_96`.
- Scripts: `2026_11_22_21` Camp Chair (ScriptName cleared), `_31` Summon Hawk assault, `_37` Ta'shkal event, `_61`, `_92`
  Counterattack!, `2026_11_23_11`, `_20`, `_22` nested timed lists, `_40` Elemental Focus and Siphon the Grave, `_50`, `_51`,
  `_52`, `2026_11_24_50`, `2026_11_25_50` and Bloodmaster's Ring, `_51`, `_53`, `_55` talent ranks, `_57` Holy Light for undead
  paladins, `2026_11_26_10`, `_14`, `2026_11_27_10` Holy Wrath stun, `_11`, `_14`, `_30`.

Scripts these need from the core part (#204, `claude/karrz-0140-core`): `classic_spell_hun_summon_hawk_missile`,
`classic_spell_hun_summon_hawk_assault`, `classic_spell_item_siphon_the_grave`, `classic_spell_pal_holy_wrath_stun`,
`classic_event_lonely_lantern_tashkal`, `classic_npc_kds_marcus_tilwell` (gap file). Until #204 is in, the server logs them
as unknown scripts at startup.

## `2026_11_29_61_world_forever_karrz_0140_world_gaps.sql`

453 rows the PTR lacks, from 25 files whose other rows we already have (Karrz rewrites by key):

- Quests: 93925 and 96602, missing entirely, with all their rows; Krol'dok No More! 94969 gets Marcus Tilwell 259253
  (template, spawn, lines, giver/ender); the Bloodmaster's Ring champion objectives, event script and conditions;
  quest_template_addon rows for 242 quests the PTR has without one.
- 85 object templates from the live client cache (`2026_11_24_83`), 5 creature templates, models, levels, 18 pet ability rows.
- 9 spawns, only of creatures with no spawn at all here (Karrz's quest files place about 1,000; the rest stand within 50 yards
  of ours or are kinds we spawn elsewhere).
- 22 of Karrz's updates in those files that still change something here (prerequisites, factions, chest loot ids, Kargra's gold).

## Left out (73 files)

- Already ours, nothing to change here: `2026_11_22_10`, `_11`, `_40`, `_41`, `_49`, `_70`, `_73`, `_81`, `_93`, `_94`, `_95`,
  `2026_11_23_30`, `2026_11_24_51`, `_53`, `_54`, `_55`, `_57`, `_58`, `2026_11_25_20`, `2026_11_27_22`, `_23`, `_63`, `_73`,
  `_90`, `2026_11_28_01`, `_20` (our consumable stacking), and the three identical to ours (`2026_11_25_00`, `2026_11_26_00`,
  `2026_11_27_60`).
- Everlake's own data imported by Karrz: `2026_11_24_95` (its 9 loot rows we lack are for creatures that drop other things),
  `2026_11_26_70`, `_71`, `2026_11_27_20`, `2026_11_22_72` (from our world data).
- Rows only on keys we have, taken in the gap file where we lack them: the quest files `2026_11_22_20`, `_22`, `_80`, `_83`,
  `_91`, `2026_11_23_32`, `_33`, `2026_11_24_34`, `_40`, `_70`, `2026_11_25_40`, `_41`, `_42`, and `2026_11_22_36`, `_38`,
  `_43`, `2026_11_24_33`, `_83`, `_90`, `_97`, `2026_11_25_21`, `2026_11_27_50`.
- Loot where our creatures already drop things: `2026_11_22_96`, `2026_11_24_30`, `_31`, `_32` (Karrz's Wowhead lists for
  Drowned City, Krol'dok and dungeon trash and bosses, items seen twice or more), `_97` (Kargra's items), `2026_11_22_74`
  (classic bosses from a fan database; moves Sneed's drops off the Shredder). Only item rows nothing here drops are taken.
- Karrz's own guids we do not have: `2026_11_22_14`, `_62` (Forced Disarmament positions), `_76` (spawns his Alcaz layout
  deletes again), `_75` (Dunston Willis: spawned here already), `2026_11_25_30` (the Sellsword stands here), `2026_11_27_12`
  (Narassin's Strongbox: ours exists with its own loot id).
- `2026_11_23_10`: binds Hawk 264850 to `classic_npc_hunter_hawk`, which our core does not have (we keep our hawk AI).
- `2026_11_26_11` Demonic Brand: needs `classic_talent_warl_demonic_brand_debuff` / `_searing_pain`, which neither our core nor
  #204 has.
- `2026_11_23_31` writ coin pouches: ours already pay money (a plain INSERT would fail on our rows).
- `2026_11_24_61` and `2026_11_24_82`: ours, Karrz adds Russian/Chinese locale rows and a comment (English client only).
- `2026_11_27_21`, `_24`: delete rows we never had.
- Never taken (rule): anything filling `creature_classic_melee` or `classic_spell_info` (none in 0.1.40), the AE loot default.

## Checked

- Scratch MySQL 8.0, our world schema with our custom world files, strict mode as the PTR: every file here (and the dungeon
  file) runs twice in name order with no errors; every table has the same row count after the second run.
- Spawns of the whole files: none closer than 10 yards to a spawn of the same creature on the PTR (Riverglades after its own
  removals), except two objects of `2026_11_21_32`/`_33` within 50 yards.
- **Not done:** worldserver start, in game.
