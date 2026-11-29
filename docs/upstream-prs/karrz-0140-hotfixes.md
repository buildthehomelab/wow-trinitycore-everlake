# Karrz 0.1.40: hotfix records

From Karrz1/ForeverCore 0.1.40 (`forever` `fed11fd515`), 20 hotfix files, checked against the PTR hotfixes on 2026-11-29.
One file: `sql/custom/hotfixes/2026_11_29_62_hotfixes_forever_karrz_0140_records.sql`.

As for 0.1.39 (`karrz-0139-hotfixes.md`): Karrz deletes records by ID across every build and inserts his copy. The PTR already
has most of them, many on build 71091 from our own live push import, so only records whose ID the PTR does not have on any
build are taken (254 records), each with its own valid hotfix_data rows (225, Status 1; table hashes matched by record id
inside each file; ids 2105600-2107193 were free on the PTR).

| Karrz file | Records the PTR lacked |
|---|---|
| `2026_11_24_10` live pushes 114311-114359 | 32 items with their ItemSparse rows, 3 quests (QuestV2) |
| `2026_11_24_12` late live records 113071-114101 | 21 item currency costs, 16 player conditions, spell effects / misc / names / visuals, 7 locations, a creature display |
| `2026_11_27_90` live pushes 114379-114448 | 32 items, 15 spell effects, name gen, world state expression, summon properties, expected stat mod |
| `2026_11_22_11` | PlayerCondition 160975 (Honored with the Nightclaw), server side: Vayn Moongaze's honored items load |
| `2026_11_21_12`, `2026_11_22_16`, `_18` | broadcast texts 301857, 324740, 324742, 318392 (Philmor's greeting, menu 43808 in the world part) |
| `2026_11_22_13`, `2026_11_24_11` | 2 items, 2 spell effects |

Left out:

- Every record the PTR has, on any build. That includes Karrz's 71139 copies (`2026_11_27_20`, `_21`, `2026_11_28_20`) of
  records we have on 71091: our push import brings Blizzard's newer pushes itself.
- hotfix_blob rows, blob, removal and invalid hotfix_data rows (Status 2 and 3), and the hotfix_data rows of records we keep.
- Locale rows (1,054 ItemSparse, 76 SpellName, 64 BroadcastText locale rows): the realm runs the English client.
- `2026_11_22_14` Renewal Gift (ours is already live's row), `2026_11_22_20` Molten Core tier 1 (we have no server rows for
  those items), `2026_11_24_56` Escape Plan range (ours, `2026_11_24_81`).

Checked: the file runs twice on a scratch MySQL 8.0 (our hotfixes schema with our custom hotfix files, strict mode), no errors,
same row counts. Not done: a client check of the new records.
