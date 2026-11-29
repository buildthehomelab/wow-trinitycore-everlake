// DarkspearIslandsScript — Darkspear Islands (WoW Forever, map 2997, BattlemasterList 1157), 15v15, levels 30-60.
//
// Eye of the Storm rules on two islands (src/server/scripts/Battlegrounds/DarkspearIslands/battleground_darkspear_islands.cpp):
//   * four bases, CAPTURE_POINT (42) objects: assault -> 60 s -> captured. Each one's worldState1 (30837-30840) holds the
//     BattlegroundCapturePointState, which the snapshot builder's generic type-42 harvest reads, so node ownership needs no
//     per-map table. A tick every 2 s is worth 1 / 2 / 5 / 10 for 1-4 bases; 2,000 wins.
//   * the Darkspear Islands Flag (633863, NEW_FLAG 36, pickup aura 1284560) in the middle, between the islands. It scores at
//     any base the carrier's team holds (within 10 y, CheckFlagCapture, no area trigger), for 75 / 85 / 100 / 500 by the bases
//     held; dropped as 633862, back after 10 s, a new one 20 s after a capture. own_flag stays {0,0,0}, so the carrier walks
//     to the closest base its team holds (the Eye of the Storm path).
// Positions: the PTR world's gameobject rows on map 2997 and the start locations (world_safe_locs 1129970 / 1129971).
// Each team starts beside two bases: the Alliance in the north (78,1970), by Shipwreck Cove and the Abandoned Tower (the server's
// "north island"), the Horde in the south (-555,1898), by the Camp and the Ruins.

#include "../BattlegroundScript.h"
#include "../../BotSnapshotView.h"

namespace Playerbot {

namespace {

class DarkspearIslandsScript final : public BattlegroundScript
{
public:
    uint16_t bg_type_id() const override { return 1157; }  // BattlemasterList 1157 (Forever)
    char const* name() const override { return "darkspear_islands"; }

    BattlegroundAdvice get_advice(BotSnapshotView const& s) const override
    {
        BattlegroundAdvice a;
        // 15v15: one runner for the flag with two escorts, five attackers to take and retake bases, three defenders to keep the
        // two home bases (the flag scores only at a held one, and two bases already give 2 a tick), a roamer for the swing base,
        // three healers.
        a.role_by_slot = {
            BgRole::FlagCarrier,
            BgRole::FCEscort, BgRole::FCEscort,
            BgRole::Attacker, BgRole::Attacker, BgRole::Attacker, BgRole::Attacker, BgRole::Attacker,
            BgRole::Defender, BgRole::Defender, BgRole::Defender,
            BgRole::Roamer,
            BgRole::Healer, BgRole::Healer, BgRole::Healer,
        };
        a.escort_friendly_carrier = true;
        a.chase_enemy_carrier     = true;
        a.chase_melee_only        = true;   // see WarsongGulchScript.cpp
        // No class preference: a listed class makes every bot of it a carrier, and in a 15v15 that took four or five off the bases.
        // Bases are clicked to assault (42); the flag and the dropped flag are picked up (36 / 37, by entry too).
        a.auto_use_go_types   = { 42, 36, 37 };
        a.auto_use_go_entries = { 633863, 633862 };
        a.enemy_flag_x = -233.07f;
        a.enemy_flag_y = 1932.83f;
        a.enemy_flag_z =    2.29f;
        // The capture point objects. Priority 1 for the two beside the bot's own start, taken first: two bases early hold the
        // tick and give the carrier a place to score; the attackers then push the far pair.
        bool const horde = s.is_horde();
        a.nodes = {
            { -106.55f, 2136.82f,  5.83f, "Shipwreck Cove",  uint8_t(horde ? 0 : 1) },
            { -113.21f, 1745.93f, 46.27f, "Abandoned Tower", uint8_t(horde ? 0 : 1) },
            { -352.95f, 2121.09f, 46.23f, "Camp",            uint8_t(horde ? 1 : 0) },
            { -349.62f, 1738.68f,  5.66f, "Ruins",           uint8_t(horde ? 1 : 0) },
        };
        // No home_base (Eye of the Storm alike): with no base held the carrier shadows the team toward a node instead of running back
        // to the start.
        return a;
    }
};

} // anonymous

std::unique_ptr<BattlegroundScript> MakeDarkspearIslandsScript()
{
    return std::make_unique<DarkspearIslandsScript>();
}

} // namespace Playerbot
