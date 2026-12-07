# Karrz 0.1.41: world and hotfix data

From Karrz1/ForeverCore 0.1.41 (`forever` `0b3aaea353`, after 0.1.40 `fed11fd515`), checked against the PTR world on
2026-12-07, done as for 0.1.40 (`karrz-0140-world.md`). The C++ side and the SQL that goes with it are core PR #225
(`claude/karrz-0141-core`); the bots their own PR. 0.1.41 has 258 SQL files we do not have: 236 world,
19 hotfixes, 1 auth and 2 characters.

Every file was read; each key a file inserts was looked up on the PTR (quests, templates, models, gossip, spawns); the spawns
of every file were measured against the PTR spawns of the same creature or object.

## World: taken whole (160 files, Karrz's names)

Fixes, scripts, live captures, quests the PTR lacks and spawns in Karrz's own guid blocks (none of those guids is used here).
Changed from Karrz's text: the Russian/French locale statements are taken out of `2026_11_30_41`, `_44`, `2026_12_01_43`,
`2026_12_02_62`, `2026_12_04_30` and `2026_12_05_65` (English client only), and `2026_12_03_44` loses its
`spell_script_names` binding for 1287557, which core PR #225 carries (`2026_12_07_05`).

`2026_11_28_13` forever_questie_1128, `2026_11_28_14` forever_questie_1128_smugglers_paradise, `2026_11_28_21` forever_dungeon_spawns_live_spots
`2026_11_29_00` forever_attunement_to_the_core_once, `2026_11_29_01` forever_pet_claw_tame, `2026_11_29_02` forever_call_of_fire_loch_modan_heights
`2026_11_29_03` forever_daniel_profession_gossip, `2026_11_29_04` forever_deeprun_tram_middle_cars, `2026_11_29_05` forever_deeprun_tram_middle_cars_2
`2026_11_29_06` forever_valdred_moray_greymane_wall, `2026_11_29_08` forever_otts_masterwork_forging, `2026_11_29_10` forever_lumina_windsinger_fenris_keep_cell
`2026_11_29_11` forever_enchanted_silver_ingot_sfk, `2026_11_29_12` forever_riverglades_quest_credits, `2026_11_29_13` forever_wounded_soldier_pvp_flag
`2026_11_29_14` forever_riverglades_quest_objects_on_the_ground, `2026_11_29_15` forever_wounded_soldier_credit, `2026_11_29_16` forever_clubtoe_tazzik_fights
`2026_11_29_17` forever_clubtoe_tazzik_talk_then_kill, `2026_11_29_18` forever_riverglades_quest_spawns_from_wowhead, `2026_11_29_19` forever_farmers_memento_quest_drop
`2026_11_29_20` forever_illegible_recipe_drop, `2026_11_29_23` forever_apennismightier_quest_fixes, `2026_11_29_24` forever_freshwater_spout
`2026_11_29_30` forever_stockade_excavation_live_timers, `2026_11_29_44` classic_wind_sprite_smartai, `2026_11_29_60` forever_dun_garok_bottom_floor
`2026_11_29_61` forever_cozy_sleeping_bag_model, `2026_11_29_83` forever_profession_trainer_skill_levels, `2026_11_29_91` forever_riverglades_kill_quest_spawns
`2026_11_29_92` forever_questfarm_r2_garion_and_crow, `2026_11_30_00` forever_mistmantle_prowler_manor_spawns, `2026_11_30_20` forever_deeprun_tram_car_facing
`2026_11_30_40` forever_shadowy_assassin_stealth, `2026_11_30_41` forever_live_gossip_menus_1129, `2026_11_30_43` forever_live_stalkers_burning_steppes
`2026_11_30_44` forever_live_npcs_1130, `2026_11_30_45` forever_live_npcs_1130_model_info, `2026_11_30_50` forever_riverglades_live_spawn_gaps
`2026_11_30_51` forever_riverglades_spawn_health_pct, `2026_11_30_52` classic_deadmines_undead_poi_z, `2026_11_30_54` forever_rock_em_and_sock_em
`2026_11_30_56` forever_tip_the_scales, `2026_11_30_57` forever_ghostmaw_river_patrol, `2026_11_30_58` forever_one_ghostmaw
`2026_11_30_61` forever_tears_of_the_moon, `2026_11_30_70` forever_dalaran_gnomeregan_live_timers, `2026_11_30_81` forever_hillsbrad_hoard_brewers_trade_focus
`2026_11_30_82` forever_kilgar_venture_agent_gelinda, `2026_11_30_83` forever_great_cat_spirit_statue_and_blessings, `2026_11_30_84` forever_eastsea_bombardiers_on_the_ships
`2026_11_30_85` forever_boarton_shadetotem_visible, `2026_11_30_86` forever_overlord_kilgar_model_info, `2026_11_30_87` forever_dark_iron_map_drops
`2026_11_30_88` forever_apennismightier_riverglades_v3, `2026_11_30_89` forever_balnazzar_display, `2026_11_30_92` forever_my_little_friends_no_double_spawns
`2026_12_01_40` forever_live_gossip_loremaster_dibbs, `2026_12_01_41` forever_undo_gossip_loremaster_dibbs, `2026_12_01_42` forever_live_npcs_1201
`2026_12_01_43` forever_live_npcs_1201_2, `2026_12_01_44` forever_live_kit_spawns_health_pct, `2026_12_01_45` forever_live_shapers_panel_menus
`2026_12_01_46` forever_live_npcs_1201_3, `2026_12_01_50` forever_quest_race_masks_live, `2026_12_01_51` forever_wanted_kaijo_poster
`2026_12_01_52` forever_black_tome_loot, `2026_12_01_53` forever_rock_em_g45_loads, `2026_12_01_54` forever_aegis_block_only
`2026_12_01_55` forever_aegis_proc_cooldown, `2026_12_01_56` forever_southshore_assassins_live, `2026_12_01_57` forever_shaman_talent_reset_criminal_element
`2026_12_01_58` forever_apennismightier_quest_fixes_v6, `2026_12_01_59` forever_apennismightier_v6_spawn_health_pct, `2026_12_01_61` forever_shapers_terrace_area_triggers
`2026_12_01_62` forever_ruins_of_lordaeron_baron_mind_blast, `2026_12_01_71` forever_missing_quests_ek_hyjal_1_fixes, `2026_12_01_75` forever_tier05_saving_the_best_class_limits
`2026_12_01_76` forever_hyjal_spawns_health_tidy, `2026_12_01_83` forever_stonetalon_camp_kodo_factions, `2026_12_01_91` forever_ntlf9t_fork_fixes
`2026_12_01_93` forever_the_baron_no_equipment, `2026_12_01_94` forever_horgus_the_ravager_model, `2026_12_01_95` forever_defias_ambusher_model
`2026_12_01_96` forever_great_outdoors_96101_no_loop, `2026_12_01_97` forever_for_honor_second_bow, `2026_12_01_98` forever_unearthed_barrier_block_only
`2026_12_01_99` forever_spawned_creatures_client_models, `2026_12_02_10` forever_weapon_proc_rates_1201, `2026_12_02_20` forever_riverglades_live_spawns_2
`2026_12_02_21` forever_live_spawns_1202_evening, `2026_12_02_22` forever_riverglades_live_spawns_4, `2026_12_02_23` forever_live_gossip_kalimdor_1202
`2026_12_02_24` forever_live_spawns_kalimdor_1202, `2026_12_02_40` forever_gnomeregan_thermaplugg_bomb_faces, `2026_12_02_41` forever_deadmines_sneeds_shredder_wreck
`2026_12_02_43` forever_blood_and_thunder_completes, `2026_12_02_60` forever_dungeon_boss_blue_groups, `2026_12_02_61` forever_glaive_thrower_model_info
`2026_12_02_62` forever_riverglades_live_cleanup_and_sentries, `2026_12_02_63` forever_breadcrumb_follow_ups_not_locked, `2026_12_02_65` forever_quest_reports_1202b
`2026_12_02_83` command_go_creature_id, `2026_12_03_11` forever_weapon_proc_rates_1202, `2026_12_03_21` forever_reused_vanilla_spell_ids
`2026_12_03_40` forever_riverglades_event_quests, `2026_12_03_42` forever_riverglades_event_quests_fixes, `2026_12_03_43` forever_riverglades_hurley_list_timer
`2026_12_03_44` forever_riverglades_catalyst_credit, `2026_12_03_51` forever_divine_grace_one_of_a_set, `2026_12_03_53` forever_an_epic_ride_group_members
`2026_12_03_54` forever_escaping_the_shadows_escort, `2026_12_03_56` forever_azshara_hold_tincture_and_ley, `2026_12_03_60` forever_live_trainer_gaps
`2026_12_03_63` forever_live_creature_factions_1203, `2026_12_03_64` forever_live_spawns_riverglades_1203, `2026_12_03_67` forever_waylaid_crate_live_drops
`2026_12_03_68` forever_hyjal_start_item_count_1203, `2026_12_03_70` forever_winter_veil_vendors, `2026_12_03_71` forever_winter_veil_one_greench
`2026_12_03_72` forever_winter_veil_quest_chain_fixes, `2026_12_03_81` forever_azshara_blasted_lands_quest_spawns, `2026_12_03_82` forever_azshara_blasted_lands_quest_summons
`2026_12_03_83` forever_azshara_blasted_lands_quest_npc_models, `2026_12_03_84` forever_azshara_blasted_lands_ritual_spots, `2026_12_03_85` forever_azshara_magus_rimtori_model
`2026_12_03_86` forever_live_cache_1203_npcs_quest, `2026_12_03_90` forever_undead_paladin_trainers_talents, `2026_12_03_95` forever_spawned_creatures_model_info
`2026_12_03_96` forever_stepping_stones_either_note, `2026_12_03_97` forever_library_books_no_charm, `2026_12_03_98` forever_bundle_of_scrolls_loot
`2026_12_03_99` forever_stormwind_npc_model_info, `2026_12_04_01` anachronos_faction_revert, `2026_12_04_20` forever_scented_runewood_brooch
`2026_12_04_21` forever_versus_group_furbolg, `2026_12_04_22` forever_breach_gate_courtyard_door, `2026_12_04_30` forever_live_sniff_fixes_1204
`2026_12_04_31` forever_live_riverglades_gossip_1204, `2026_12_04_32` forever_live_sniff_fixes_1204c, `2026_12_04_40` forever_razorfen_downs_skeletal_servants
`2026_12_04_60` forever_threat_from_below_sizes, `2026_12_04_61` forever_for_honor_turroc_only, `2026_12_04_64` forever_jom_jom_escape_live_route
`2026_12_04_65` forever_bag_live_drops, `2026_12_05_01` forever_blackrock_drake_routes, `2026_12_05_02` forever_molten_core_lothos_teleport
`2026_12_05_30` forever_live_sniff_fixes_1205, `2026_12_05_41` forever_shapers_terrace_live_display_scales, `2026_12_05_62` forever_argent_medic_2614
`2026_12_05_65` forever_levelling_quests_kit_7_river_ends, `2026_12_05_67` forever_head_scratcher_area, `2026_12_05_68` forever_head_scratcher_area_refresh
`2026_12_05_69` forever_head_scratcher_lure_object, `2026_12_05_71` forever_simple_request_live_givers, `2026_12_05_72` forever_ironforge_guard_no_cry_loop
`2026_12_05_73` forever_alaketh_heal_friends, `2026_12_05_80` forever_edward_heartweaver_lies_dead, `2026_12_05_85` forever_hold_head_scratcher
`2026_12_05_86` forever_head_scratcher_model_unhold

Worth knowing:

- `2026_12_03_67` Waylaid Crates drop at live's per-creature rates (Wowhead and EG Link counts) instead of the flat 2 % / 8 % of
  `2026_11_20_41`: lower for most creatures, as live.
- `2026_12_04_01` gives Anachronos his original faction (776, Brood of Nozdormu) back, undoing our `2026_10_27_97`.
- `2026_12_04_65` bag drops and `2026_12_01_50` quest race masks follow live.
- `2026_12_05_65` River Ends 7790 and Rapid Escape 8152: live reuses both old REUSE ids; ours were the REUSE records (8152 in
  `disables`), so Argent Arbiter 97986 could never be offered. Taken whole so the live records replace the REUSE ones.
- `2026_12_05_85` holds Head Scratcher 92446 and `_86` releases it again: net, no `disables` row.
- `2026_12_03_40`/`_41`/`_44` move the Twilight Ritual Circle 262006 from `classic_npc_forever_twilight_ritual_circle` to SmartAI
  and the Crystal Catalyst spell script (core PR #225).
- `2026_12_02_83` adds the `.go creature id` / `.go creature spawn` command rows; the handlers are C++ (core PR).

## `2026_12_07_20_world_forever_karrz_0141_world_gaps.sql`

40 import files rewrite quests and templates the PTR already has (163 of their 177 quests are there, almost all from
Everlake's world data). Karrz deletes and re-inserts each record; here nothing is deleted. Rows are grouped (a quest record,
its objectives, its givers or enders over creatures and objects together, a template, a model, a loot item, a creature's
SmartAI, a condition group, a gossip menu, a spawn, a path) and a group is added only where the world has none of it, at the
time the file runs. Later Karrz files win over earlier ones for the same group. His INSERT ... SELECT statements stay
(INSERT IGNORE; loot ones only for items not dropped yet), his UPDATEs follow in file order (quest giver flags, class masks
of the tier 0.5 quests, factions and gold from live, provided item counts, English names). On the PTR this adds, among
others, the 10 of these quests it lacks, objectives of quests it has without any (many Hyjal and Riverglades quests),
missing quest_template_addon rows, the creature and object templates and models it lacks, and about 580 creature and 150
object spawns in Karrz's guid blocks.

`2026_11_29_07` forever_a_moon_kissed_blade, `2026_11_29_21` forever_shendralas_chain_quests, `2026_11_29_22` forever_riverglades_alliance_breadcrumbs
`2026_11_29_84` forever_missing_camp_features, `2026_11_29_90` forever_questfarm_hyjal_and_missing_quests, `2026_11_30_42` forever_live_creature_templates_1129
`2026_11_30_55` forever_rock_em_and_sock_em_quest_row, `2026_11_30_80` forever_not_my_circus, `2026_11_30_91` forever_my_little_friends
`2026_12_01_30` forever_missing_quests_kalimdor_1, `2026_12_01_70` forever_missing_quests_ek_hyjal_1, `2026_12_01_72` forever_missing_quests_ek_hyjal_2
`2026_12_01_73` forever_missing_quests_ek_hyjal_3, `2026_12_01_74` forever_hyjal_quest_target_spawns, `2026_12_01_90` forever_new_live_quests_1
`2026_12_02_25` forever_live_hyjal_templates_1202, `2026_12_02_26` forever_live_velician_quest_1202, `2026_12_02_42` forever_blood_and_thunder
`2026_12_03_31` forever_eglink_quests_1203, `2026_12_03_41` forever_riverglades_event_quests_records, `2026_12_03_45` forever_zephras_ancient_hilt_eluviana
`2026_12_03_46` forever_riding_quests, `2026_12_03_47` forever_crafting_sign_quests, `2026_12_03_48` forever_orgrimmar_tier05_mokvar
`2026_12_03_49` forever_azshara_blasted_lands_quests, `2026_12_03_50` forever_an_epic_ride_theramore, `2026_12_03_52` forever_harborage_visions_of_another
`2026_12_03_55` forever_azshara_blasted_lands_quests_2, `2026_12_03_58` forever_a_void_path, `2026_12_03_61` forever_levelling_quests_kit_1
`2026_12_03_62` forever_levelling_quests_kit_2, `2026_12_03_65` forever_live_hyjal_fitting_end_1203, `2026_12_03_66` forever_live_hyjal_templates_1203
`2026_12_03_80` forever_azshara_blasted_lands_quest_npcs, `2026_12_05_40` forever_forgotten_brazier_executor_asharell, `2026_12_05_60` forever_levelling_quests_kit_3
`2026_12_05_61` forever_levelling_quests_kit_4_hyjal, `2026_12_05_63` forever_levelling_quests_kit_5, `2026_12_05_64` forever_levelling_quests_kit_6_head_scratcher
`2026_12_05_66` forever_levelling_quests_kit_8_final_death

Two lines from Karrz files we already have under our own names are added at the end: Fairbanks' spawn without flag
overrides (`2026_12_05_70`, ours `2026_12_04_03`) and the chasing Stormwind kid's path (`2026_12_03_57`, ours
`2026_11_24_9001`).

## `2026_12_07_21_world_forever_karrz_0141_no_double_spawns.sql`

Our world already places some of the same spots (our gap batches and the world data use Wowhead pins too). On the PTR, 97
of Karrz's 2,784 new spawns stand within 5 yards of a spawn of the same entry (31 of those Karrz's `2026_11_30_92` already
removes). This file removes each 0.1.41 spawn (by its guid block) that has another spawn of the same entry within 5 yards,
with its addon, pool and event rows. Ours stay. Spawns 5-30 yards from ours (about 120, mostly pins at least 8 yards apart in
Karrz's quest target files) are left.

## `2026_12_07_22_world_forever_issues_537_523.sql`: ForeverCore issues

- #537 Night Elf Courier 268925 gets the permanent feign-death aura 29266 (as other Forever corpses, 252155 and 253372), so
  quest 86574's body lies dead. No script uses him.
- #523 `.tele dalaran` pointed at Northrend (map 571). It now uses the Skyborne Dalaran landing of spell 1278902 (map 0).
  28 classic Dalaran Crater spawns stand 2 yards or more below the ground of Forever's Dalaran (Everlake's terrain and building
  floors): removed. Crater spawns on the ground stay.
- #533 (four Blackrock Soldiers on the Flame Crest spirit healer): the PTR has no creature near that spirit healer
  (20040528); nothing to change here.

## Hotfixes: `2026_12_07_20_hotfixes_forever_karrz_0141_records.sql`

17 of the 19 files, records we do not push yet: live sniff records of 29 November and 4 December (spell texts with 43
hotfix_blob rows, areas, anim kits, broadcast texts, items), gossip and greeting texts, the Scepter of the Abandoned effect,
and the item_effect series `2026_12_01_50`-`_55` and `2026_12_02_72`. The last takes the stand-in caster-weapon effects off:
our core already reads the caster bonus from ItemSparse (`ITEM_FLAG5_CLASSIC_CASTER_*`), so with the stand-ins those weapons
got the bonus twice. Records we push already (`2026_12_06_00` and earlier) are skipped (86 records, 88 hotfix_data rows), and
a ruRU locale record. hotfix_data gets our ids 2118200-2119135 (936 rows, 136 of them live's Status 2 removals),
UniqueId = Id - 2000000 + 1397720000, VerifiedBuild 71309.

Left out: `2026_11_29_41` (currency 3469 cap, ours in `2026_11_27_00`), `2026_12_03_10` (the same as our `2026_12_02_00`).

## Left out

- English client only: `2026_11_29_09` (frFR names), `2026_11_30_53`, `_59` (ruRU quest texts).
- AuctionHouseBot: `2026_12_04_50` (market prices are another change's).
- Everlake's own data imported back: `2026_11_29_50`, `_52`, `2026_11_30_10`, `2026_12_03_30`.
- Already ours under another name: `2026_11_29_40` (`2026_11_29_01`), `_41` (`2026_11_28_01`), `_42` (`2026_11_29_00`), `_43`
  (`2026_11_28_00`), `_51` (`2026_12_06_22`), `_81` (`2026_11_29_61`), `_82` (`2026_11_29_62`), `2026_11_30_90` (`2026_12_06_21`),
  `2026_12_01_80` (`2026_11_26_30`), `_81` (`2026_12_06_20`), `2026_12_02_00` (`2026_12_04_01`), `_80` (`2026_12_04_00`), `_82`
  (`2026_12_04_02`), `2026_12_03_10` (`2026_12_02_11`), `_57` (`2026_11_24_9001`), `2026_12_05_70` (`2026_12_04_03`),
  `2026_12_07_11` (`2026_11_23_10`); `2026_11_30_30` (event 17 gating, ours in `2026_12_04_00`).
- In core PR #225: `2026_11_30_60` Templar's Bulwark, `2026_12_02_11` Blizzard / Arcane Concentration, `2026_12_05_50` Hamhock.
- `2026_11_29_70` pet scaling: rebinds 415429/416189 to `spell_forever_pet_scaling`; we keep our
  `classic_spell_hun_pet_scaling` / `classic_spell_warl_pet_scaling`.
- `2026_12_01_82` hunter AP shares: our core has them in `ClassicHunterApShare.h`; the table is not read here.
- `2026_12_01_60` Shaper's Terrace panel bosses: removes the bosses' standing spawns and binds the Archival Panels to
  `classic_go_shapers_archival_panel`, which we do not have; our own `go_shapers_archival_panel` calls the bosses. Its texts
  and Nanaya's conditions would need that script; `2026_12_01_61` (area triggers, Nanaya's lines) is taken.
- Lil Timmy `2026_11_30_31`, `2026_12_02_81`: we keep the VMaNGOS path 800455010.
- Explosive Trap rank 3: `2026_12_03_20` adds a script row that `2026_12_05_90` removes again.
- Auth `2026_12_05_70` (build 71309: ours `2026_12_06_01`); characters `2026_11_30_30` (ours `2026_12_04_00`) and
  `2026_11_30_80` former character achievements (not taken with the core part either).

## Checked

- Scratch MySQL 8.0 (strict mode as the PTR), a fresh world: our base schema, every world update and custom file, then every
  world file of this PR in name order: no errors; the whole set a second time: no errors. Each file was then run twice in a
  row: no errors, and every table it touches has the same CHECKSUM after the second run. (Run as a whole set a second time,
  `creature`, loot, quest and versus-group tables come out different, because later Karrz files rewrite rows that earlier
  ones write, as his files do among themselves; the updater runs each file once.)
- Hotfixes: the records file on our hotfixes database twice, no errors; no hotfix_data id or UniqueId collides.
- Scripts named by the taken files: all in our core or in core PR #225 (`classic_spell_forever_crystal_catalyst`, the
  `.go creature` handlers).
- **Not done:** worldserver start, in game, the PTR itself.
