# Karrz 0.1.40: core and scripts

From Karrz1/ForeverCore `forever` `fed11fd515` (0.1.40), the part outside `sql/custom/world`, `sql/custom/hotfixes`,
`src/modules/PlayerbotV2` and `sql/playerbot_v2`: Karrz's 0.1.39.1 -> 0.1.40 diff (`25be61f58f..fed11fd515`) applied 3-way onto
`everlake` `99defd7ec5`, then file by file against ours. Karrz's tree is not merged; where his file and ours took different
roads to the same fix, ours stays.

0.1.39.1 (`d3358c21dc..25be61f58f`) is only world SQL (the dungeon door, lever and event scripts). Both of its script files are
in ours byte for byte (`2026_11_22_47`, `2026_11_22_48`, see karrz-0139-levers-raid-loot.md); `2026_11_11_29` (.tele ids) was
left out then on purpose.

## Taken

Network and session
- Auto loot with full bags: the extra `CMSG_LOOT_ITEM` of a second are dropped, not a kick (a 148 fps client with three items it
  could not carry was kicked). The packet loop goes on past a dropped one.
- Packet headers under 4 bytes are malformed (`IsValidSize` / `IsValidLargeSize`).
- Camp rest in a chair: a sit that comes with the chair's near teleport waits for the seat move to land
  (`UpdatePendingCampfireRest`, called from `Player::Update`), so the rest is no longer removed the moment it starts. The Camp
  Chair's fire counts from the chair's spot. Our rule that standing up does not end the rest (forever-bugs #115) is kept: standing
  up only cancels a rest still waiting for its seat.
- Graveyard list: the client gets the WorldSafeLocs id, not the graveyard row's key.

Player, inventory and character sheet
- Key ring: the client's 32 key slots (InvSlots 112..143, container -2). `PLAYER_SLOT_END` 108 -> 144, `KEYRING_SLOT_*`,
  `IsKeyRingPos` / `CanGoInKeyRing` (Keys bag family only), store, count, destroy and zone-limited checks over it, and
  `ActivePlayerData` grows to 144 InvSlots with every later changes-mask bit moved by 36 (`UpdateFields` equal to Karrz's).
- Character sheet hit: `UiHitModifier` / `UiSpellHitModifier` are set (they were never written: no hit shown with Precision or
  +hit gear), `SPELL_AURA_MOD_HIT_CHANCE` gets a handler that refreshes them. Unit data bits 100..127 for 70425+ clients (ranged
  attack power and ranged damage went into unknown fields: the character window kept the login values).
- "+N Defense" auras raise defense skill (Anticipation, set bonuses) and refresh dodge, parry and block.
- Inspect: the 71037 trait layout (two int32 and a list), the old one for 70959 clients.
- Items with no sell price and no gold-cost override flag sell by the item level formula, as on live (Tim's Lost Rib 412 copper);
  their own price still wins whenever they have one, and the override flag still means unsellable.
- An area with no exploration bit (AreaBit -1) is not explored (no shift by a negative bit).
- A resurrection onto a caster standing a little under the floor model puts the player on the floor.
- Quest area-trigger objectives already stood in count at accept.
- GM invisibility shows the invisibility state visual on the GM.

Pets and transports
- An owner's pet, guardians and minions within 30 y board a ship with the owner and leave it with them
  (`Transport::BoardOwnersCompanions` / `LeaveWithOwner`); a pet loaded or summoned beside an owner on a ship rides it; a creature
  on a ship paths straight over the deck.
- A warlock demon saved as the current pet keeps its auras (Soul Link broke on every autosave).
- A tamed rare beast keeps its own name; pet names in the owner's locale.
- Pets keep a self buff that lasts until cancelled (Blood Pact, Paranoia) up out of combat.
- Guardian resistances: the full total goes in the resistance field (trained resistance ranks were lost into the bonus field).

Spells
- Volley and other channels hold Auto Shot until they end (the shot cut Volley at its first tick).
- Hunter's Mark: one per hunter (`SPELL_ATTR5_LIMIT_N`, one target; ranks told apart by spell family flags in `IsSingleTargetWith`).
- `SPELL_ATTR1_THREAT_ONLY_ON_MISS`: a hit leaves the target out of combat and adds no threat (Pick Pocket engaged the mark).
- A triggered "Self Only" range effect on the unit the triggering hit struck has no range check (Improved Concussive Shot,
  Improved Starfire, Bow and Gun Specialization procs failed).
- Combo points from an energize send no power update first (the client counted the point twice).
- The Great Cat Spirit (1309054) effect 1 hits the caster. Find Treasure stacks on top of another tracker.
- Scripts: Siphon the Grave 4-piece only below 15% mana; Holy Wrath stuns Undead and Demons (429147); Fire Nova names the Fire
  Totem in its error; Poised gets its passive back after a fight and never procs its marker; Summon Hawk's missile summons the
  18 s hawk (1293248) and sends it at the struck enemy.

Dungeons and world scripts
- `classic_respawn.h`: respawn by spawn id (a corpse that already left the map came back from nothing). Used by the boss pack
  reset, Tomb of the Seven (BRD), the BRS incarcerators and stadium, Razorgore's guards and Grethok, Maraudon's spewed larva,
  Golemagg's ragers, Onyxia's warders, Ouro's spawner, the Anubisath Sentinels, Uldaman's keepers and Venoxis' cobras.
  `Creature::Respawn` removes a spawn's corpse first, so a scripted reset no longer waits for it to decay.
- Stratholme: abominations that leave the map dead stop counting, Ramstein stays until killed (a 30 min despawn left the Baron
  unattackable).
- Uldaman: a script-summoned consumable chest (Archaedas' Ancient Treasure) is deleted once looted, not refilled.
- Shadowfang Keep: the freed prisoner's instance data (1 = DONE) opens the Courtyard Door.
- Doors and buttons opened by another gameobject's script open with no unit (cell levers, the Shadowforge Lock). Quest giver
  objects with their own gossip can always be clicked (the Un'Goro Crystal Pylons).
- BRD: Hurley Blackbreath waits for his SmartAI's signal (he stayed invisible), woken golems are attackable.
- Krol'dok: the Marcus Tilwell escort (Krol'dok No More!, 94969).
- Stranglethorn: Yenniku stays released for 60 s; Ashenvale: Ruul fails the quest for the group on death and keeps his bear form
  through an evade; Winterspring: the Lonely Lantern calls Ta'shkal; the camp profession features count and replace their basic
  feature; the old Camp Chair object script is gone (see Camp rest above).
- A loot roll that takes a corpse's last item empties the corpse (sparkle off, skinnable).
- Creature lines aimed at a player fill in $n, $c, $r and $g in the listener's language.
- Weather: live 71037 heavy rain and snow ids (580, 628-630).
- ObjectMgr: `creature_summoned_data` mount display checks reset the right field.

Alcaz Prison and Blackmaw Hold (his live capture, into our scripts)
- Ours stay Everlake's own scripts on our world data's entries and ScriptNames; what 0.1.40 learned from live goes into them.
- Alcaz Prison (live clear of 26 November, 71139): Wrex, Katerina, The Questioner and Blazeroar yell on aggro; Blazeroar speaks at
  his reveal, enrages 28 s after it (then every 45 s, with the emote) and speaks on death.
- Blackmaw Hold (live capture of 27 November): live's first casts and repeats for Withermaw, Bonesnout, Impaan, Bloodmane,
  Clawbert, the Behemoth and Varrox, Impaan's and Bloodmane's own summon spells, the pull yells, Varrox' fixed 24.7 s cycle, the
  Behemoth's Vicious Maul. Clawbert cannot die: at 1 health the Behemoth eats him (Best Served Cold), he says his lines and goes,
  then Thunder Roar; a wipe brings Clawbert back.
- Shaper's Terrace has no core change in 0.1.40.

## Kept as Everlake's

- MySQL reconnect (#164) and the shutdown save order: Karrz took ours, so his `MySQLConnection` and `Main.cpp` hunks are in ours
  already; his `DatabaseWorkerPool::Close` drain is left out because ours (`WaitForEmptyQueue`) drains the same queue.
- Consumable stacking (#177): ours keeps the elixir crit group 1400910 next to the stat group 1400920; his has only 1400920. His
  is not better: without 1400910 the crit elixirs stack their crit.
- Bank sort: ours sorts the character bank tabs; his `BagSorter` bank model (one bank bag plus bought bags) is left out.
- Bag swap with items: ours moves the items before the move checks; his `exchangeFullBag` shortcut is left out.
- Spell coefficient level penalty: ours has none under level 20 (as WoW Forever) and downranks by the caster's level, so his
  "triggered spell takes the aura's level" fix has nothing to fix here.
- Demonic Brand, Swiftmend's idol, Arcane Missiles' Arcane Concentration share, Demonic Aegis, Dreamstate, Execute's rage,
  Flurry and Unbridled Wrath, Libram of Light, Devouring Contagion critters, Vampiric Embrace, Genesis on Hurricane, Ice Lance's
  coefficient, Night Watchman's Torch, the Judgement proc rule, the BIH bounds check, battleground roles, the Incubus entry,
  the turn rate packet, transport same-map jumps, the Windfury Unruly Winds null check: in ours already (several from us).
- Summon Hawk's hawk AI: ours (`classic_npc_hun_summoned_hawk`, the 71139 rules: sticks to the summon target, takes the
  hunter's target, Dismiss Pet). His `classic_npc_hunter_hawk` is left out.
- Clients 71091 and 71139: our auth rows `2026_11_24_91` and `2026_11_26_01` already exist; his two are not added.
  `Realm.AlsoAcceptBuilds` is set in the Everlake repo.

## Left out

- `Loot.EnableAELoot = 0` and its config default (Everlake keeps area loot on).
- `src/server/game/AuctionHouseBot/*` and `tests/game/AuctionBotMarketPrice.cpp` (PR #201).
- `AllCreatureScript` / `AllGameObjectScript` (creature and gameobject add, remove, engage, leave combat, death, appear and use
  hooks): nothing in Karrz's core or his 0.1.40 bots calls them.
- The rogue combo point diagnostic log in `Unit::SetPower`.
- `Player::BotSheathHold` / `SetBotSheathHold` (and the resheath change in `Player::Update`) and `Player::GetMirrorTimerLeft`:
  core hooks only the bots use; they come with the bots PR (#203), `GetMirrorTimerLeft` rewritten there for our `MirrorTimer`.
- `ClassicFormation.cpp` in `tests/CMakeLists.txt` (a bots test). `BattlegroundRole.cpp`: ours is the same test.

## For the data PR

The scripts here need these rows (Karrz's file in brackets):
- `spell_script_names`: 1321560 `classic_spell_item_siphon_the_grave` (`2026_11_23_40`); 2812, 10318, 429145, 429146
  `classic_spell_pal_holy_wrath_stun` (`2026_11_27_10`); 1312639 `classic_spell_hun_summon_hawk_missile` and 1293248
  `classic_spell_hun_summon_hawk_assault` (`2026_11_22_31`). Not `2026_11_23_10`: it points Hawk 264850 at his
  `classic_npc_hunter_hawk`, which is not here.
- Marcus Tilwell 259253: `classic_npc_kds_marcus_tilwell` and his three lines (`2026_11_24_70`).
- Event 104925: `classic_event_lonely_lantern_tashkal` (`2026_11_22_37`).
- Camp Chair 612275: ScriptName cleared (`2026_11_22_21`); ours sets `classic_go_camp_chair` in `2026_10_02_08`.
- Alcaz Prison lines: `creature_text` groups 0 (255391, 256236, 257016, 255702) and 1-3 (255702) (the `creature_text` part of
  `2026_11_27_40`).
- Clawbert 247996: `creature_text` groups 0-5 (`2026_11_27_44`).
- Hurley Blackbreath's SmartAI waiting for data 1 1 (actionlist 953700) is in our world data already.

## Checked

- `clang++ -fsyntax-only` (no PCH, `TRINITY_PLAYERBOT_V2`, `DT_VIRTUAL_QUERYFILTER`) on all 52 changed `.cpp` files: clean;
  `-Wall -Wextra` on the hand-merged script files and `Player.cpp`: no new warnings. `tests/game/ClassicKeyRing.cpp` with its
  static checks (the UpdateFields bit layout) as `static_assert`: clean.
- **Not done:** link, unit test run (this PR's CI), worldserver start, anything in game. The key ring and the changes-mask shift
  need a client check: open the key ring, loot a key, log out and in.
