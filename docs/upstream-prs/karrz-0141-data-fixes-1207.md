# Karrz 0.1.41: two data fixes (7 December 2026)

## ForeverCore PR #514: Shaper's Terrace boss spots and scales

`sql/custom/world/2026_12_07_50_world_forever_shapers_terrace_titanosaur_floor.sql`

Taken:
- Titanosaur (253201, spawn 48141045) moved from z 18.327 (under the floor, the boss falls without end) to the spot Karrz
  read with `.gps` in game. Our spawn is the same row from his 0.1.40 capture (`2026_11_29_60`), so his guard matches it as is.

Left out:
- Template scales (44 `creature_template.scale` rows, Titanosaur 2.5): we set live's per-display scales in
  `creature_template_model.DisplayScale` (`2026_12_05_41`, Titanosaur 1.6); live sends template scale 1 for these creatures,
  so his values on top would make them far too big.
- Vitrix (272561, spawn 48140005) and Bolt (262081, spawn 48140001): we have no such spawns. Ours are summoned by their
  Archival Panels (`classic_instance_shapers_terrace`), so his moves match no row.
- Izha'Rel (253218, 48141082) and Tor'Rel (261811, 48141187): their spawns stand on the ground among their ravasaur pack
  (same heights as the creatures around them), so there is nothing to fix; Karrz calls his new spots provisional, waiting on
  patrols and crystal spawns.

## Karrz-playerbots-wow-forever issue #49: transmogrifiers with no option

`sql/custom/world/2026_12_07_51_world_forever_transmogrifier_menus.sql`

Fyrenz Vishonar (270581, spawned in Eastern Kingdoms) and Mon'ye (270582, Kalimdor) were linked by our own world data
(`2026_11_28_115_world_everlake_gossip_text_on_live`, which Karrz copied) to greeting-only menus 2998112 and 2998113, so
their window had no transmogrify option. They now use menu 44189, Spellweaver Thaldris's live menu: same greeting and the
"I want to transmogrify my gear." option (OptionNpc 34). Same fix as Karrz's. Thaldris already had 44189 and was skipped by
that file, so she was fine.
