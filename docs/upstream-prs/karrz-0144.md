# Karrz ForeverCore 0.1.43 / 0.1.44 (forever-bots c5ae5c0074, forever 719197e827)

Merged as git history on 23 December 2026 from merge base da0b263600 (0.1.42.1): first `forever-bots`, then the two commits only on
`forever` (#656 item charges, #658 Southshore assassins raid).

## Ours kept

- Rage by weapon speed, hit chance passed to pets, no pet owner-stat scaling, Illumination on effect 2, Unbridled Wrath, hunter
  ranged attack power.
- LazyKey module, weapon speed code, quest launch, material stock in the auction house (Karrz's commodity and market stock run
  beside it), the database transaction retry (with Karrz's outage ride-out around it).
- Windfury Totem: his proc rules, our "Flametongue does nothing under Windfury" and our rage script. His
  `classic_spell_sha_windfury_totem_attack` is not in this core, and `2026_12_20_61` here only removes its binding.
- `creature_classic_melee` stays empty (decided 9 November 2026). Ten of his files change it with values measured on live:
  `2026_12_23_97` empties the table at the end.

## Changed on the way in

- **Bot migrations:** his 0082, 0083, 0084 are our 0098, 0099, 0100.
- **hotfix_data ids:** 21xxxxx moved up by 2000000 as before; `2026_12_20_60` and `2026_12_23_60` by 2030000 (4169000-4169999,
  4171000-4171999), clear of our 4150000-4155527.
- **Our 16 December live file runs first now:** `2026_12_16_10_hotfixes_forever_live_hotfixes_71427_2.sql` is renamed to
  `2026_12_11_50_...`. Karrz's files of 12-15 December hold newer values for the same items (235 raid items at item level 68-72, ours
  had 65). On an existing realm his files run after ours either way; on a new one the old name undid them. The updater sees the same
  hash and only renames its entry.
- **Client key 8345** (`2026_12_23_61`): live sends its real bytes since build 71619 and no Karrz file has it.
- **Thera Duskwhisper (268606):** the world import and Karrz both place her; `2026_12_23_99` keeps the import's spawn.
- **`.lazy`:** his `2026_12_03_00_auth_command_lazy.sql` (permission 1005) is left out: 1005 is our `.profession`, `.lazy` is 1007.
  `2026_12_14_95` (build 71427) is left out too, our `2026_12_15_00` has it.
- **Item charges:** read by the effect's index. This replaces our legacy slot rule (advocaite #301) and its test: the 71346 and later
  clients showed healthstones and mana gems grey with it.
- **Revelation enchant (1248806):** both cores had a script. His is kept (newer log counts) with our in-combat rule; ours is removed
  and `2026_12_23_98` drops its binding.
- **Blackmaw Hold:** his Withermaw, Unbound Spirit ritual and Bramblesnap under our script names. Krol'dok Stronghold: his file.

## Open ForeverCore pull requests taken

#621 #630 #635 #636 #641 #645 #657 #660 #662 #664 #665 #666 #667 #668. Already in: #530, #575, #579, #598, #599, #629, #631, #632.

Left out: #522 (removes portal objects ours places), #580 (no live source), #581, #611, #624 (in 0.1.44 already), #637 (needs a navmesh
rebuild), #626 (228 files), and the optional features #642-#655, #661.

## After a merge like this one

- A script both sides wrote under different names compiles and binds twice. Compare `spell_script_names` per spell before and after.
- Raid terrain for Hyjal Summit and The Barrow Deeps comes from the client files, not from this repository.
