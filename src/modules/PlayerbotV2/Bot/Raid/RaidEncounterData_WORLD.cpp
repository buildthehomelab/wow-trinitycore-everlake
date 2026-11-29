#include "RaidEncounters.h"

// Open-world raid bosses: Lord Kazzak (Blasted Lands, map 0), Azuregos (Azshara, map 1) and the four Dragons of Nightmare (Ysondre,
// Lethon, Emeriss, Taerar). The dragons rotate between Duskwood and the Hinterlands (map 0) and Ashenvale and Feralas (map 1) with the
// Dragons of Nightmare event (Custom/Classic/world/classic_world_event_dragons_of_nightmare.cpp), so their rules are on both maps.
// These rule sets are keyed by continent like the raids are by map, but the raid brain plans for a group on a continent only while it
// fights one of the bosses below (RaidBrain.cpp Brain::Update), and every other reader of the rules matches an entry, a spell or an aura
// listed here, so a raid group questing on the continent is untouched.
// Outdoors the PvE group coordinator does not plan (it buckets dungeon maps only), so the interruptFirst and priority rows below take
// effect only through the raid brain's own readers (movement, dispels, retaunts, tank facing); the kick order and the kill order are the
// bots' usual ones there. They are kept so the rules read the same if the coordinator ever plans on a continent.
//
// Sources:
//   Azuregos 6109, Lord Kazzak 12397: SmartAI rows from the VMaNGOS spell lists (world smart_scripts, "VMaNGOS spell list 61090 /
//   123970"); spell texts from the client data.
//   The dragons: src/server/scripts/World/boss_emerald_dragons.cpp (14887-14890, shared emerald_dragonAI).

namespace Playerbot::Raid {

namespace {

constexpr uint32_t kYsondre = 14887;
constexpr uint32_t kLethon  = 14888;
constexpr uint32_t kEmeriss = 14889;
constexpr uint32_t kTaerar  = 14890;

void RegisterDragonsOfNightmare(RaidRules& r)
{
    for (uint32_t dragon : { kYsondre, kLethon, kEmeriss, kTaerar })
    {
        r.bosses.push_back(dragon);
        // Noxious Breath 24818 (a cone in front: 400 nature every 3 s and +10 s on every cooldown) and Tail Sweep 15847 (800 and a knockback
        // in a cone behind, 30 y) every few seconds: the raid stands on her flanks and the tank turns her away, as for Onyxia's ground phase.
        r.avoidFrontal.push_back({ dragon, 30.0f, kOnyFrontHalfDeg, Who::NonTank, 0.0f, 100.0f, 0.0f, false, kOnyConeMarginDeg });
        r.avoidFrontal.push_back({ dragon, 30.0f, kOnyTailHalfDeg, Who::NonTank, 180.0f, 100.0f, 0.0f, false, kOnyConeMarginDeg });
        r.faceAway.push_back({ dragon });
        // Summon Player 24776 ports whoever has the most threat in front of her when they wander off: a tank picks her back up.
        r.retaunt.push_back(dragon);
    }
    // Seeping Fog: Dream Fog 15224 clouds drift over the ground and put whoever touches them to sleep (Sleep 24778).
    r.avoidCreature.push_back({ 15224, 8.0f, Who::NonTank });   // the tank keeps the dragon where it is
    // Ysondre: Lightning Wave 24819 arcs between nearby players (up to 10, more damage each jump): the ranged and the healers spread. Her
    // Demented Druid Spirits 15260 (at 75 / 50 / 25 percent) die first.
    r.spread.push_back({ kYsondre, 10.0f, Who::Ranged });
    r.spread.push_back({ kYsondre, 10.0f, Who::Healer });
    r.priority.push_back({ 15260, 4 });
    // Lethon: the Spirit Shades 15261 his Draw Spirit pulls out of the raid walk to him and heal him when they reach him: killed first.
    r.priority.push_back({ 15261, 6 });
    // Emeriss: Volatile Infection 24928 (2 min, 1000 nature to the carrier's nearby allies every 5 s) goes on her victim, usually the tank
    // (DoCastVictim): a tank carrying it stays on her, any other carrier leaves the raid, and the ranged and healers keep clear of a carrier.
    // Putrid Mushrooms (game object 180517) grow where a player died: keep off them.
    r.carrierRun.push_back({ 24928, 12.0f, Who::NonTank });
    r.avoidCarrier.push_back({ 24928, 10.0f, Who::Ranged });   // UNVERIFIED radius ("nearby allies" in the spell text)
    r.avoidCarrier.push_back({ 24928, 10.0f, Who::Healer });
    r.avoidGameObject.push_back({ 180517, 8.0f, Who::Anyone });
    // Taerar: Bellowing Roar 22686 fears the raid; at 75 / 50 / 25 percent he vanishes and three Shades of Taerar 15302 fight instead:
    // they die first.
    r.priority.push_back({ 15302, 4 });
}

} // namespace

void RegisterWorldBossesEasternKingdoms(RaidRules& r)
{
    r.name = "Eastern Kingdoms world bosses";
    // LORD KAZZAK (12397, Blasted Lands): Mark of Kazzak 21056 drains 250 mana a second and explodes on a target with none left, and Twisted
    // Reflection 21063 heals him 25,000 whenever its target is hit: both magic, both taken off at once. Void Bolt 21066 (1.5 s cast, 50%
    // slow) is kicked. Capture Soul 21054 heals him for every player who dies; Frenzy 21340 after 3 minutes (the PvE coordinator's
    // tranquilize takes any aura the shot removes).
    r.bosses.push_back(12397);
    r.dispel.push_back({ 21056, DispelKind::Magic, true });
    r.dispel.push_back({ 21063, DispelKind::Magic, true });
    r.interruptFirst.push_back(21066);
    // Shadow Bolt Volley 21341 (30 y) and Thunderclap 8078 round him: the casters and healers keep out of his melee.
    r.avoidEnemy.push_back({ 12397, 12.0f, Who::Ranged });
    r.avoidEnemy.push_back({ 12397, 12.0f, Who::Healer });
    // Cleave 16044 in front: the tank turns him away.
    r.faceAway.push_back({ 12397 });
    RegisterDragonsOfNightmare(r);
}

void RegisterWorldBossesKalimdor(RaidRules& r)
{
    r.name = "Kalimdor world bosses";
    // AZUREGOS (6109, Azshara): Frost Breath 21099 (2 s cast, a cone in front, steals mana and slows), Cleave 19983 and Chill 21098
    // (850 frost round him, attack speed -300%) on the melee, Manastorm 21097 (a 10 s ground storm, drains mana), Reflection 22067 (10 s,
    // reflects harmful spells: the school hints keep the casters off a reflecting enemy), and Arcane Vacuum 21147, which pulls everybody
    // near him to him and wipes their threat: a tank taunts him back.
    r.bosses.push_back(6109);
    r.avoidFrontal.push_back({ 6109, 30.0f, 60.0f, Who::NonTank });
    r.faceAway.push_back({ 6109 });
    r.avoidGroundEffect.push_back({ 6109, 21097, 2.0f, Who::Anyone });
    r.avoidEnemy.push_back({ 6109, 12.0f, Who::Ranged });
    r.avoidEnemy.push_back({ 6109, 12.0f, Who::Healer });
    r.retaunt.push_back(6109);
    RegisterDragonsOfNightmare(r);
}

} // namespace Playerbot::Raid
