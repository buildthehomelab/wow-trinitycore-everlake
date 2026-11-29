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

## Discipline
- Never edit a numbered migration after it ships. Add a new one to amend.
- Each migration is self-contained: no cross-file dependencies on application order beyond numbering.
- Reversibility documented in the file header.
