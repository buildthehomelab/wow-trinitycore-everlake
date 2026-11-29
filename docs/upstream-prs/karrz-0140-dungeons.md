# Karrz 0.1.40: Alcaz Prison, Blackmaw Hold and The Shaper's Terrace as live has them

From Karrz1/ForeverCore 0.1.40 (`forever` `fed11fd515`), checked against the PTR world on 2026-11-29. One file:
`sql/custom/world/2026_11_29_60_world_forever_karrz_0140_dungeons_live.sql`.

Karrz rebuilt the three dungeons from live captures (25-26 November, client 1.60.1.71139: a full walk through The Shaper's
Terrace, three runs into Blackmaw Hold with one full clear, a full clear of Alcaz Prison). Ours were Everlake's INFERRED spots
(world data 2026_11_18_961, 2026_11_19_962/963, moved onto EG Link spots by 2026_11_28_30). So ours are replaced, not added to.

## What the file does

1. Removes every creature and object spawn of ours on the three maps, by guid: creatures 974000000-974000140 (Blackmaw),
   974001000-974001032 and Mason Connery 48120078 (Alcaz), 974002000-974002101 and the Seeping Slimes 920014007/8 (Shaper's
   Terrace); objects 920019604-920019619 (Blackmaw's totems and Root Caps), the Shaper's crystals, journal and panels
   (920019620, 920027300-920027303, 920027310, 974002100-974002104). Their formations, per-spawn SmartAI, pools, linked
   respawns, events and addons go with them (the PTR had none).
2. Adds the 32 creature templates and 52 object templates live has there and we lacked (with models, levels, model sizes).
3. Adds live's spawns: 444 creatures and 147 objects (Shaper's Terrace), 314 and 52 (Blackmaw Hold), 114 and 28 (Alcaz Prison),
   Karrz's guids 48141000-48142999 and 48150000-48150999 (free on the PTR). The Questioner walks his room on live's path.
4. Live's levels, health and factions (Karrz's 2026_11_25_83/84, 2026_11_26_42/43/46, 2026_11_27_40 updates, unchanged).
5. The bosses' lines (live broadcast texts): Wrex, Katerina, The Questioner, Blazeroar, the Defias and Chaplains, Clawbert.
   The core part of this port (`claude/karrz-0140-core`) has Alcaz's script say them.
6. Wrex's Overseer's Keyring on every kill (it opens the Maximum Security Door), the Blood Red Bandana at live's 13.9%.
7. The way in and out on our own triggers and safe locations (Karrz moved his own ids): see the file.

## Changed from Karrz

- Not taken: the five panel bosses Karrz keeps standing in The Shaper's Terrace (Cinder, Snowtalon, Bolt, Vitrix, Nanaya):
  our `classic_instance_shapers_terrace` summons them at the panels. His Perfumed Note 630604 standing by Blazeroar: our
  `classic_instance_alcaz_prison` places it when Blazeroar dies. His note entry moves (2026_11_24_98, 2026_11_27_25): ours.
- Not taken: his hand-placed layouts (2026_11_22_77/78/79, 2026_11_23_24, 2026_11_24_73, 2026_11_24_80) and his way-in
  files as written: they are superseded by the live files, or keyed on his own trigger ids 34-38 and safe locations 1104124-8.
- Blackmaw Hold, Varrox Bleakhoof: live has him in the deep chamber at -62 with an Instance Portal 51 yards away; ours stood
  at -101. Our trigger down (2976) now lands by the portal (INFERRED spot, how live brings players down is not in a capture),
  and our trigger back up (2977) moves onto the portal.

## Kept

Every template's AI, ScriptName, loot and gold; the instance scripts and their boss entries; the panels' gossip script and its
templates; trigger and safe location ids.

## For the realm owner

- **Tidemistress Ca'zass is spawned anyway.** Live's full clear never showed her, but the user chose to keep her so the instance's five-boss count (finder, lockout) can finish. Guid 48150114 at Karrz's bot-scenario spot (-8763.29, 2924.71, 6.69), INFERRED.
  Her template and her boss slot in `classic_instance_alcaz_prison` stay. If anything counts all five Alcaz bosses (a
  lockout, a dungeon finder reward, a bot route), it now waits on a boss that is not there.
- Mopes and Gortek the Apprentice (Blackmaw), the two Stone Guardians and the Ravasaur Trappers and Assassins (Shaper's
  Terrace), the second Defias Mercenary and Alcaz Jailer entries (271780, 271784): live has none, so none are spawned.
  No quest uses them.
- The Shaper's Terrace panels: live puts the Ice 673584 beside Archival Panel 672256 and Fire beside 673520. Our script has
  672256 as Vitrix's (green) and 673520 as Bolt's (yellow), INFERRED; live points to 672256 = Snowtalon (ice) and
  673520 = Cinder (fire). Script side, not changed here.
- Bot routes (#203) that walk to our old boss spots need the new ones.

## Checked

- Scratch MySQL 8.0 (our world schema with our custom world files, strict mode as the PTR): the file runs twice with no
  errors, together with the rest of this port, and every table has the same row count after the second run.
- **Not done:** worldserver start, in game, a bot run.
