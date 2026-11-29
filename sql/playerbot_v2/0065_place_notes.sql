-- Migration: 0065_place_notes
-- Date:    2026-11-29
-- Purpose: Per-dungeon / raid / battleground / arena notes for the bots' chat (Bot/BotPlaceNotes.h). A bot inside one of these maps gets its note in
--          the chat-model instructions (Playerbot.ChatModel) and in the bot bridge's "prompt", so it can say which boss is next,
--          which door needs what and which fight wipes groups, instead of the generic "don't invent places".
--
--          playerbot_v2_place_note
--            map_id   the instance map
--            name     the place, for people reading the table (the note names it too)
--            enabled  0 = leave the note out without deleting it
--            note     a few sentences, said to the model as "What you know about this place: <note>". Keep it under about
--                     120 words: the chat model's whole prompt has to fit Playerbot.ChatModel.ContextLength (2048).
--
--          Boss lists of the Forever dungeons and the classic routes follow the bot dungeon scripts (Bot/Dungeon/Scripts) and
--          the dungeon route migrations 0043-0053. Level ranges are approximate. Edit rows freely: `.playerbot reload` reads
--          them without a restart, and INSERT IGNORE keeps an edited row if this file is ever run again.
--          No note contains a ';' (the migration runner splits statements on it).
--          Numbered 0065 because the upstream forever-bots branch already uses 0063-0064.
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_place_note).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_place_note (
    map_id   INT UNSIGNED     NOT NULL,
    name     VARCHAR(64)      NOT NULL,
    enabled  TINYINT UNSIGNED NOT NULL DEFAULT 1,
    note     TEXT             NOT NULL,
    PRIMARY KEY (map_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_place_note (map_id, name, note) VALUES
(389, 'Ragefire Chasm',
    'Ragefire Chasm, under Orgrimmar, a dungeon for about level 13-18. Bosses in order: Oggleflint, Taragaman the Hungerer, Jergosh the Invoker, Bazzalan. Jergosh curses and casts Immolate, so interrupt and dispel him. Short run, mostly troggs and cultists of the Searing Blade.'),
(43, 'Wailing Caverns',
    'Wailing Caverns, in the Barrens, about level 17-24. Bosses: Lady Anacondra, Lord Cobrahn, Kresh, Lord Pythas, Skum, Lord Serpentis, Verdan the Everliving, Mutanus the Devourer. The four Fanglords cast Sleep and heal, so interrupt them. Killing all four Fanglords lets the Disciple of Naralex start his escort at the entrance, which ends with Mutanus. The caves are a maze, so stay with the group.'),
(36, 'The Deadmines',
    'The Deadmines, in Westfall under Moonbrook, about level 17-24. Bosses in order: Rhahk''Zor, Sneed in his Shredder, Gilnid, Mr. Smite, Captain Greenskin, Edwin VanCleef. Cookie is in the cove too. Rhahk''Zor, Sneed and Gilnid each open the next door when they die. Someone uses the Defias Cannon to blow open the Iron Clad Door to the cove. Mr. Smite stuns everyone when he changes weapons. VanCleef calls Defias helpers at low health, kill them fast.'),
(33, 'Shadowfang Keep',
    'Shadowfang Keep, in Silverpine Forest, about level 22-30. Bosses in order: Rethilgore, Razorclaw the Butcher, Baron Silverlaine, Commander Springvale, Odo the Blindwatcher, Fenrus the Devourer, Wolf Master Nandos, Archmage Arugal. Killing Rethilgore lets you free the prisoners in the cells next to him. Springvale heals himself, interrupt him. Arugal teleports around the room and turns people into worgen.'),
(48, 'Blackfathom Deeps',
    'Blackfathom Deeps, on the coast of Ashenvale, about level 24-32. Bosses: Ghamoo-ra, Lady Sarevess, Gelihast, Twilight Lord Kelris, Old Serra''kis, Aku''mai. A lot of swimming, watch your breath. After Kelris, light the four fires of Aku''mai around the altar. Each one brings waves of adds, then the door to Aku''mai opens.'),
(34, 'The Stockade',
    'The Stockade, the prison in Stormwind, about level 22-30. Bosses: Targorr the Dread, Kam Deepfury, Hamhock, Bazil Thredd, Dextren Ward, and sometimes the rare Bruegal Ironknuckle. Short corridors full of prisoners, so pull carefully or the packs chain together.'),
(90, 'Gnomeregan',
    'Gnomeregan, the gnome city in Dun Morogh, about level 29-38. Bosses: Grubbis, Viscous Fallout, Electrocutioner 6000, Crowd Pummeler 9-60, Mekgineer Thermaplugg. Long and confusing, lots of mechanical adds and radiation. Thermaplugg''s room has bomb vents on the walls, someone presses the buttons to stop the bombs.'),
(47, 'Razorfen Kraul',
    'Razorfen Kraul, in the southern Barrens, about level 30-40. Bosses: Roogug, Aggem Thorncurse, Death Speaker Jargba, Overlord Ramtusk, Agathelos the Raging, Charlga Razorflank. Quilboar casters heal and the thorn mazes are easy to get lost in. Charlga heals herself, interrupt her.'),
(189, 'Scarlet Monastery',
    'Scarlet Monastery, in Tirisfal Glades, four wings. Graveyard (about level 28-38): Interrogator Vishas, Bloodmage Thalnos. Library (about 29-39): Houndmaster Loksey, Arcanist Doan, who drops Detonation and needs to be out-ranged. Armory (about 32-42): Herod, who whirlwinds, step back from him. Cathedral (about 35-45): Scarlet Commander Mograine, then High Inquisitor Whitemane, who puts the group to sleep and raises Mograine. Kill her while he is down.'),
(129, 'Razorfen Downs',
    'Razorfen Downs, in the southern Barrens, about level 37-46. Bosses: Tuten''kash, Mordresh Fire Eye, Glutton, Amnennar the Coldbringer, and sometimes the rare Ragglesnout. Lots of undead, shadow and frost damage. The gong in the middle summons Tuten''kash with spider waves.'),
(70, 'Uldaman',
    'Uldaman, in the Badlands, about level 41-51. Bosses: Revelosh, the Lost Dwarves (Baelog, Eric and Olaf), Ironaya, Obsidian Sentinel, Ancient Stone Keeper, Galgann Firehammer, Grimlok, Archaedas. Ironaya knocks people back and stomps. At Archaedas his statues and vault warders wake up in waves, kill the adds or the healer gets overwhelmed.'),
(209, 'Zul''Farrak',
    'Zul''Farrak, in Tanaris, about level 44-54. Bosses: Antu''sul, Theka the Martyr, Witch Doctor Zum''rah, Nekrum and Shadowpriest Sezz''ziz, Hydromancer Velratha, Gahz''rilla, Chief Ukorz Sandscalp, Ruuzlu. The pyramid stairs event: free Sergeant Bly''s group, then hold the top of the stairs against waves of trolls. Gahz''rilla is summoned at the pool with the Mallet of Zul''Farrak.'),
(349, 'Maraudon',
    'Maraudon, in Desolace, about level 46-55. Purple and orange wings lead to the inner caves. Bosses: Noxxion, Razorlash, Lord Vyletongue, Celebras the Cursed, Landslide, Tinkerer Gizlock, Rotgrip, Princess Theradras. Celebras gives the Scepter of Celebras quest. Theradras knocks people back and spawns adds, keep the fight away from the edges.'),
(109, 'Sunken Temple',
    'Sunken Temple (Temple of Atal''Hakkar), in the Swamp of Sorrows, about level 50-60. Touch the six Atal''ai statues in the right order to summon Atal''alarion. Then Morphaz and Hazzas, Jammal''an the Prophet (kill the six Atal''ai Defenders on the balconies first to drop his forcefield), Weaver, Dreamscythe and the Shade of Eranikus. Jammal''an hexes people, dispel it.'),
(230, 'Blackrock Depths',
    'Blackrock Depths, in Blackrock Mountain, about level 52-60. A huge dungeon. Main bosses: High Interrogator Gerstahn, Lord Roccor, the Ring of Law arena, Pyromancer Loregrain, Lord Incendius, Fineous Darkvire, Bael''Gar, General Angerforge, Golem Lord Argelmach, Plugger Spazzring in the Grim Guzzler, Ambassador Flamelash, the Seven in their tomb, Magmus, and Emperor Dagran Thaurissan with Princess Moira. The Shadowforge Key opens many doors. Light both braziers to open the way to Magmus. Never kill Moira first.'),
(229, 'Blackrock Spire',
    'Blackrock Spire, in Blackrock Mountain, about level 55-60. Lower Spire: Highlord Omokk, Shadow Hunter Vosh''gajin, War Master Voone, Mother Smolderweb, Quartermaster Zigris, Halycon, Overlord Wyrmthalak. Upper Spire needs the Seal of Ascension: Pyroguard Emberseer (kill the orc casters in the rune rooms first), Solakar Flamewreath, the stadium event with Lord Victor Nefarius''s waves then Gyth and Warchief Rend Blackhand, The Beast and General Drakkisath.'),
(429, 'Dire Maul',
    'Dire Maul, in Feralas, about level 55-60, three wings. East: Pusillin, Hydrospawn, Lethtendris, Zevrim Thornhoof, Alzzin the Wildshaper. West: Tendris Warpwood, Illyanna Ravenoak, Magister Kalendris, Immol''thar (kill the guards at the five pylons first to drop his forcefield), Prince Tortheldrin. North: Guard Mol''dar, Stomper Kreeg, Guard Fengus, Guard Slip''kik, Captain Kromcrush, King Gordok. Leave the guards alive and kill only Gordok for the tribute chest.'),
(289, 'Scholomance',
    'Scholomance, on Caer Darrow in the Western Plaguelands, about level 58-60. Needs the Skeleton Key. Bosses: Kirtonos the Herald (summoned with the Blood of Innocents), Jandice Barov, who splits into images, Rattlegore, Ras Frostwhisper, Instructor Malicia, Doctor Theolen Krastinov, Lorekeeper Polkelt, The Ravenian, Lord Alexei Barov, Lady Illucia Barov, Vectus, and Darkmaster Gandling, who sends people to the side rooms. Shadow damage hits hard.'),
(329, 'Stratholme',
    'Stratholme, in the Eastern Plaguelands, about level 58-60. Live side (main gate): Timmy the Cruel, Malor the Zealous, Cannon Master Willey, Archivist Galford, Grand Crusader Dathrohan, who becomes Balnazzar. Undead side (service gate): Magistrate Barthilas, Nerub''enkan, Baroness Anastari, Maleki the Pallid, Ramstein the Gorger, Baron Rivendare. Kill the Acolytes at each of the three ziggurats to open the gates to Baron Rivendare. A timed run under 45 minutes saves Ysida for a quest reward.'),
(2959, 'City of Dalaran',
    'City of Dalaran, a Forever dungeon for about level 28-33. Enter through the sewer grate. Atrexis the Grave Knight comes first and his death opens the way up into the city. Lyn the Ignored only appears if someone burns the Tome of Dalaran in her circle. In the city square, Arcane Anomaly, Arcanic Enigma and Unstable Sentinel open the Prismatic Doors to the Fel Ancient. Mana Devourer and the Fel Ancient open the portal to the Violet Chamber, where the Shade of the Archmage waits.'),
(2998, 'Excavation Site',
    'Excavation Site in the Wetlands, a Forever dungeon for about level 25-30. Bosses: Saltspine, Shadetooth, Highland Horror, then the Relic Guardian last. The Relic Guardian stays asleep until someone uses the Archival Panel.'),
(2970, 'The Drowned City',
    'The Drowned City, a Forever dungeon for about level 35-40. Bosses in order: Zul''Alai, Var''Taka, Captain Dreadrise, the Deathless Guardians (Deathless Marrow), and Min''loth the Serpent at the end. The Primeval Elemental in the pool of the flooded quarter is optional and awake from the start.'),
(3039, 'Krol''dok Stronghold',
    'Krol''dok Stronghold, a Forever dungeon for about level 40-45. Bosses in order: Slavecrusher Grox, Twilight Commander Zarmok, Handler Ashka, Nar''gurk, and Overlord Mugg at the end. Bossman Toof guards the way to Mugg.'),
(2994, 'Alcaz Prison',
    'Alcaz Prison, a Forever dungeon for about level 50-55. Bosses in order: Overseer Wrex, Katerina the Cleaner, The Questioner, Tidemistress Ca''zass, and Blazeroar last.'),
(2974, 'Blackmaw Hold',
    'Blackmaw Hold, a Forever dungeon for about level 55-60. Bosses in order: Withermaw, Bonesnout the Unbroken, Impaan the Imprisoner, the Unbound Spirit, the Blackmaw Behemoth, Elder Shaman Bloodmane, and Varrox Bleakhoof last. The Unbound Spirit can''t be hurt until Elder Bramblesnap''s ritual has run, which starts when the group comes near him.'),
(3001, 'The Shaper''s Terrace',
    'The Shaper''s Terrace, a Forever dungeon for about level 58-60, a long one full of beasts and dinosaurs. Bosses in order: Venomridge, Bolt, Cinder, Tor''Rel and Izha''Rel together, Snowtalon, Vitrix, Titanosaur, Thunderhoof, King Op, the Direhorn Matriarch, and Nanaya last.'),
(3065, 'The Hall of Thanes',
    'The Hall of Thanes, a dwarven Forever dungeon. Bosses: Faldrim Anvilmar, Magmatus, Plunder, Durgen Dirgehammer. The iron doors on the straight hall stay shut, so go round by the north to Faldrim. His death opens the way south to Magmatus. Plunder''s death opens the iron door east, and the vault door to Durgen is opened by hand.'),
(2999, 'Ruins of Lordaeron',
    'Ruins of Lordaeron, a Forever dungeon in the old capital. Bosses: Witherfang, who patrols, Rath''mael, The Butcher, The Abandoned, who comes out of the statue in the courtyard, and Bjork.'),
(489, 'Warsong Gulch',
    'Warsong Gulch, the 10-player capture the flag battleground in Ashenvale. Take the enemy flag from their base and bring it to your own flag stand while your own flag is home. First to 3 captures wins. Escort your carrier, kill theirs, and keep a defender or two at home. Carrying the flag stops you from mounting.'),
(2106, 'Warsong Gulch (modern map)',
    'Warsong Gulch, the 10-player capture the flag battleground in Ashenvale. Take the enemy flag from their base and bring it to your own flag stand while your own flag is home. First to 3 captures wins. Escort your carrier, kill theirs, and keep a defender or two at home. Carrying the flag stops you from mounting.'),
(529, 'Arathi Basin',
    'Arathi Basin, the 15-player battleground in the Arathi Highlands. Five bases: Stables, Lumber Mill, Blacksmith, Mine and Farm. Click a banner to assault it, and it turns after 1 minute if nobody stops you. More bases mean faster resources, first to 2,000 wins. Holding three bases and defending them beats chasing all five.'),
(2107, 'Arathi Basin (modern map)',
    'Arathi Basin, the 15-player battleground in the Arathi Highlands. Five bases: Stables, Lumber Mill, Blacksmith, Mine and Farm. Click a banner to assault it, and it turns after 1 minute if nobody stops you. More bases mean faster resources, first to 2,000 wins. Holding three bases and defending them beats chasing all five.'),
(30, 'Alterac Valley',
    'Alterac Valley, the 40-player battleground in the Alterac Mountains. Each side burns the enemy''s towers and bunkers (5 minutes after an assault), takes graveyards, and kills the enemy general, Vanndar Stormpike or Drek''Thar, in his base. Reinforcements drop with every death, every tower lost and the captains. Clear the towers before you pull the general.'),
(2997, 'Darkspear Islands',
    'Darkspear Islands, the 15-player Forever battleground. Four bases: Shipwreck Cove and the Abandoned Tower by the Alliance start, the Camp and the Ruins by the Horde start. An assault turns a base after 1 minute. Bases give points every 2 seconds, more for each base held. The flag in the middle between the islands scores at any base your team holds, worth more the more bases you hold. First to 2,000 wins.'),
(3200, 'Mak''gora Arena (Ring of Law)',
    'Mak''gora, the arena in the Ring of Law of Blackrock Depths: a round open floor about 40 yards across with walls all round and no pillars, so there is no line of sight to break. Teams come in through the gates. Stay together, kill the healer first or keep them crowd-controlled, and save your defensive cooldowns for the burst.'),
(409, 'Molten Core',
    'Molten Core, the 40-player raid in Blackrock Depths. Bosses: Lucifron, Magmadar, Gehennas, Garr, Baron Geddon, Shazzrah, Sulfuron Harbinger, Golemagg the Incinerator, Majordomo Executus, Ragnaros. Douse the runes with Aqual Quintessence to bring out Majordomo. Fire resistance helps. Geddon''s Living Bomb: run out of the raid. Magmadar fears, Garr has firesworn adds that explode. Ragnaros knocks the melee back, and after about 3 minutes he submerges and sends 8 Sons of Flame, kill them before he comes back.'),
(249, 'Onyxia''s Lair',
    'Onyxia''s Lair, in Dustwallow Marsh, a 40-player raid with one boss, Onyxia. Phase 1 tank her on the ground, nobody stands in front or behind her. Phase 2 at 65% she flies, dodge her Fireball and Deep Breath and kill the whelps. Phase 3 at 40% she lands, the floor erupts and she fears with Bellowing Roar. Fear wards and tremor totems help.'),
(469, 'Blackwing Lair',
    'Blackwing Lair, the 40-player raid at the top of Blackrock Spire. Bosses: Razorgore the Untamed (destroy the eggs while controlling him), Vaelastrasz the Corrupt (Burning Adrenaline, move out when you get it), Broodlord Lashlayer, Firemaw, Ebonroc, Flamegor, Chromaggus and Nefarian. Onyxia Scale Cloaks are needed for Nefarian''s Shadow Flame. Nefarian calls a class out every so often.'),
(309, 'Zul''Gurub',
    'Zul''Gurub, the 20-player troll raid in Stranglethorn Vale. Bosses: High Priestess Jeklik, High Priest Venoxis, High Priestess Mar''li, Bloodlord Mandokir, High Priest Thekal, High Priestess Arlokk, Jin''do the Hexxer, Hakkar the Soulflayer. Optional: Gahz''ranka, Gri''lek, Hazza''rah, Renataki, Wushoolay. Each priest you kill weakens Hakkar.'),
(509, 'Ruins of Ahn''Qiraj',
    'Ruins of Ahn''Qiraj, the 20-player raid in Silithus. Bosses: Kurinnaxx, General Rajaxx and his waves, Moam, Buru the Gorger, Ayamiss the Hunter, Ossirian the Unscarred. Ossirian takes reduced damage unless pulled to a crystal, which makes him weak to one school of magic.'),
(531, 'Temple of Ahn''Qiraj',
    'Temple of Ahn''Qiraj, the 40-player raid in Silithus. Bosses: Prophet Skeram, the Bug Trio (Vem, Kri and Yauj), Battleguard Sartura, Fankriss the Unyielding, Viscidus, Princess Huhuran, the Twin Emperors Vek''lor and Vek''nilash, Ouro, and C''Thun at the end. Nature resistance helps for Huhuran and Viscidus. C''Thun''s eye beams chain, so spread out.'),
(533, 'Naxxramas',
    'Naxxramas, the 40-player necropolis over Stratholme. Four wings. Arachnid: Anub''Rekhan, Grand Widow Faerlina, Maexxna. Plague: Noth the Plaguebringer, Heigan the Unclean (dance through the safe lanes), Loatheb. Military: Instructor Razuvious, Gothik the Harvester, the Four Horsemen. Construct: Patchwerk, Grobbulus, Gluth, Thaddius (positive and negative charges). Then Sapphiron and Kel''Thuzad in the frostwyrm lair.');
