# Playerbot V2 — SQL migrations

Per `v2/SCHEMA.md`. Migration files in this directory are numbered, append-only, and idempotent. Run by `Persistence/PlayerbotMigrationMgr` at module init.

For full setup instructions (schema creation, config, world fixes) see
`v2/INSTALL.md`.

## Order
Applied in ascending numeric order; each file records itself in
`playerbot_v2_schema_version`. Current set:

- `0001_init.sql` — schema_version + core tables (account, character, personality, preferences, population_target)
- `0002`–`0014` — owner/squad control, talent builds, population columns, guild metadata, world metadata, leveling zone, fleet vitals, archetype, craft orders, stuck-objective ledger
- `0015_name_pool.sql` — the curated ~107k-row random bot **name pool** (`playerbots_names`), shipped with use-state reset so a fresh install starts with the whole pool available
- `0016`–`0017` — talent builds for 12.1, shared-database split
- `0018_companion_roster.sql` — `companion_saved` on `playerbot_v2_character`: the owner's saved companion roster
- `0019_bot_texts.sql` — (shared DB) the bots' speech lines and per-key speak chances, carried over from the ike3 build's `ai_playerbot_texts`
- `0020_starter_pet_granted.sql` — `playerbot_v2_character.starter_pet_granted`: a hunter companion's starter pet is granted once, never again after its owner abandons it
- `0022_bot_text_weight.sql` — (shared DB) `playerbot_v2_bot_text.weight`: a line's relative odds within its key, restoring the ike3 lines that 0019's unique key had collapsed
- `0023_companion_gear_varied.sql` — `playerbot_v2_character.gear_varied`: a companion geared before per-bot gear variety gets one full gear re-roll, then never again
- `0024_companion_role.sql` — `playerbot_v2_character.companion_role`: a companion's declared role (tank/healer/dps), kept across relog, `.bot call` and restart
- `0025_owner_gear_mode.sql` — `playerbot_v2_owner_gear`: the gear mode (match / best / t1 / t2 / t3) an owner chose for their companions, per owner account
- `0038_owner_language.sql` — `playerbot_v2_owner_language`: the language (en / ru) a player chose for the bots' replies with `.bot language`, per account
- `0040_companion_talent_code.sql` — `playerbot_v2_character.companion_talents`: a companion's own talent build, given as a Wowhead Forever talent calculator code (`change talents <link>`), kept across relog and restart
- `0041_bot_text_fixes.sql` — (shared DB) removes stock lines that read as nonsense or as a bot: the `suggest_something` line that was only `%zone_name`, and "dont ask me %s, im just a bot"
- `0042_bot_text_meta_lines.sql` — (shared DB) removes four "not understood" replies that talk about the chat like a program ("getting confused from chat again", "i will attempt to understand that comment", ...)
- `0043`–`0053` — dungeon routes (Forever dungeons, Dire Maul, Blackrock Depths, Upper Blackrock Spire, Sunken Temple, Maraudon)
- `0065_place_notes.sql` — (shared DB) `playerbot_v2_place_note`: per-dungeon / raid / battleground / arena notes (bosses in order, doors, the fights that wipe groups, the objective) added to the bots' chat-model instructions inside that map (Bot/BotPlaceNotes.h). Numbered past upstream forever-bots' 0063-0064
- `0066_place_tactics.sql` — (shared DB) `playerbot_v2_place_tactic`: hand-written per-dungeon tactics merged into the bots' dungeon advice (kill first, interrupt, cc, avoid_aura, ignore, pull_alone, pull_back spots): pull-back spots for the crowded rooms of every classic and Forever dungeon, and kill-first / cc / pull-alone rows from the Wowhead Forever dungeon guides
- `0067_excavation_ruins_scholomance_routes.sql` — (shared DB) dungeon routes for Excavation Site: Wetlands (map 2998), Ruins of Lordaeron (map 2999) and Scholomance (map 289), built from their navmesh with mmap_probe
- `0068_quest_tactics.sql` — (shared DB) `playerbot_v2_quest_tactic`: per-quest tactics for the bots (skip, group, solo, kill_first, use_at_hp, note; Bot/Quest/QuestTactics.h), with kill-first rows for the healers of 27 classic quest camps (28 rows)
- `0069_profession_tactics.sql` — (shared DB) `playerbot_v2_profession_tactic`: hand overrides (prefer / avoid a recipe) for the bots' profession plan (Bot/Profession/ProfessionTactics.h), which works out the recipe to craft, the vendor reagents and trainer trips from the realm's data
- `0070_auction_tactics.sql` — (shared DB) `playerbot_v2_auction_tactic`: per-item auction house overrides for the bots (never_sell, floor, price; Bot/Auction/AuctionTactics.h); no rows yet
- `0071_queue_tactics.sql` — (shared DB) `playerbot_v2_queue_tactic`: the bots' battleground / arena / dungeon finder queue mix (healer places per battleground, which battlegrounds bots join on their own, premade and arena healers, dungeon finder classes, what guild event nights go to; Fleet/QueueTactics.h)
- `0072_world_event_tactics.sql` — (shared DB) `playerbot_v2_world_event_tactic`: world event visits (a share of the free bots go to the Darkmoon Faire, festival sites, Booty Bay's fishing contest and stay a while) and the Call to Arms battleground preference (Bot/World/WorldEventTactics.h)
- Karrz1/ForeverCore 0.1.40, renumbered (his number in brackets; his 0067 is our 9003, already applied):
  - `0073_companion_owner_orders.sql` [0060] — `playerbot_v2_character.owner_orders`: a companion's standing "loot all" and "gather on" orders, kept across relog, `.bot call` and restart. The worldserver refuses to start the module without it (`kRequiredCharactersMigration`)
  - `0074_drowned_city_marrow_crumb.sql` [0061] — (shared DB) Drowned City route crumb 107 off Deathless Marrow's dais
  - `0075_blackmaw_hold_route_varrox_room.sql` [0062] — (shared DB) Blackmaw Hold route tail to Varrox (replaced again by 0081)
  - `0076_playerbot_rpg_names.sql` [0063] — (shared DB) tables `playerbots_race_names`, `playerbots_surnames`, `playerbots_surname_parts`
  - `0077_playerbot_rpg_names_data.sql` [0064] — (shared DB) their rows: race and sex first names, whole surnames, surname halves
  - `0078_wailing_caverns_route_to_the_cliff_link.sql` [0065] — (shared DB) Wailing Caverns route from Skum straight to Serpentis' cliff link
  - `0079_alcaz_prison_route_west_wing_first.sql` [0066] — (shared DB) Alcaz Prison route, west wing first (replaced again by 0083)
  - `0080_shapers_terrace_route_from_the_live_landing.sql` [0068] — (shared DB) Shaper's Terrace route and the one-way drop from live's landing
  - `0081_blackmaw_hold_route_from_the_live_landing.sql` [0069] — (shared DB) Blackmaw Hold route from live's landing, the one-way fall to Varrox
  - `0082_shapers_terrace_route_not_through_the_titanic_door.sql` [0070] — (shared DB) Shaper's Terrace route without the walk through the locked Titanic Door
  - `0083_alcaz_prison_route_as_live_clears_it.sql` [0071] — (shared DB) Alcaz Prison route in live's kill order, through the doors the rogue picks
- `0084_bot_text_tavern_line.sql` — (shared DB) Karrz's reworded tavern line ("more people should hit the tavern") on our 9003 row
- `0085_pvp_zone_tactics.sql` — (shared DB) `playerbot_v2_pvp_zone_tactic`: the bots' world PvP zones (attack chance per contested zone, hunter raids on enemy towns and shared quest camps, town defence, Silithyst gathering and turn-in in Silithus, zone notes for the chat model; Bot/World/PvpZoneTactics.h)
- `0086_world_boss_tactics.sql` — (shared DB) `playerbot_v2_world_boss_tactic`: what the world bots do while a world boss is up (low bots keep out of its ground, one bot calls it out in General, level 58+ bots wait nearby and join once players fight it; Bot/World/WorldBossTactics.h)
- `0087_outdoor_elite_tactics.sql` — (shared DB) `playerbot_v2_outdoor_elite_tactic`: how the world bots treat the elites of the open world (solo bots under the level keep out of the elite camps and step out of the way of roaming elites; a few bots of the right level gather by a group elite such as Hogger, ask for more in General and pull it together; Bot/World/OutdoorEliteTactics.h)
- `0088_rare_tactics.sql` — (shared DB) rows of kind `rare` in `playerbot_v2_outdoor_elite_tactic`: the open-world rares and rare elites (a bot near one calls it out in General; after 10 minutes left to the players, bots of the right level hunt it, alone for a plain rare or a few together for a rare elite; solo bots under the level step out of a rare elite's way; tameable beasts get the callout only; Bot/World/OutdoorEliteTactics.h)
- `0089_world_pvp_towers.sql` — (shared DB) rows of kind `tower` in `playerbot_v2_pvp_zone_tactic`: the four Eastern Plaguelands towers (hunter bots on tower duty go to the tower their side needs most, stand on the banner and fight for it until their side holds it; outnumbered defenders call for help in General; Bot/World/PvpZoneTactics.h)
- `0090_fishing_tactics.sql` — (shared DB) `playerbot_v2_fishing_tactic`: which share of the free bots go fishing in each zone (pools that are up, else plain water by a pool's spawn or a fishing trainer); loaded by `Bot/World/FishingTactics.h`, reloaded by `.playerbot reload`.
- Karrz1/ForeverCore 0.1.41 bots, renumbered (his number in brackets):
  - `0091_blackrock_depths_route_through_the_ring_of_law.sql` [0072] — (shared DB) Blackrock Depths route to Pyromancer Loregrain through the Ring of Law and the stands (281 crumbs), not under his balcony
  - `0092_blackrock_depths_route_into_the_ring_of_law_trigger.sql` [0073] — (shared DB) the same route with a crumb on the Ring of Law's area trigger 1526, so the bots start the event as a player does
  - `0093_shapers_terrace_route_to_the_green_panel.sql` [0074] — (shared DB) Shaper's Terrace route with the leg from Tor'Rel to the green Archival Panel that calls Vitrix (228 crumbs)
- Karrz1/ForeverCore PR #538 (OxideGer, ForeverBot Creator), renumbered (his number in brackets):
  - `0094_forever_bot_creator.sql` [0075] — `playerbot_v2_creator_cooldown` (the Creator's per-account cooldowns, kept across restarts) and `playerbot_v2_creator_audit` (what players created, renamed and restyled, and refused attempts). The Creator stays off without it (`Creator::kRequiredMigration`), whatever `Playerbot.Creator.Enable` says
- Karrz1/ForeverCore 0.1.42 bots, renumbered (his number in brackets):
  - `0095_bot_won_item.sql` [0076] — `playerbot_v2_bot_won_item`: the equipment pieces a companion looted itself, which the live gear re-roll (`.bot regear`) leaves on
  - `0096_world_bots_off_gm_island.sql` [0080] — (characters) world bots asleep on GM Island go back to their hearthstone spot
  - `0097_world_bots_off_gm_island_again.sql` [0081] — (characters) the same, run once more after his second GM Island fix
- Karrz1/ForeverCore 0.1.43 / 0.1.44 bots, renumbered (his number in brackets):
  - `0098_barrens_chat.sql` [0082] — (shared DB) `suggest_barrens`: Barrens General chatter that world bots in The Barrens post alongside ike3's generic lines
  - `0099_companion_formation_spacing.sql` [0083] — `playerbot_v2_character.formation_spacing` / `spacing_yd`: a companion's spacing order, kept across relog, `.bot call` and restart (`kRequiredCharactersMigration`)
  - `0100_barrens_chat_more.sql` [0084] — (shared DB) more `suggest_barrens` lines
- `9003_bot_text_pools.sql` — (shared DB) the say / party / guild chat lines that were hard-coded, moved into the text table (Karrz's 0067)

## Discipline
- Never edit a numbered migration after it ships. Add a new one to amend.
- Each migration is self-contained: no cross-file dependencies on application order beyond numbering.
- Reversibility documented in the file header.
