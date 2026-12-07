/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// advocaite/TrinityCore#266: the Classic 1.60 client has no PetSpellPower in ActivePlayerData. Writing a value the client does not
// expect shifts every later field (client crash when a summon consumed a soul shard). Since Karrz 0.1.41 the retail bit 116 holds
// UiRangedHitModifier, the Classic client's bit 120 (the float before HomeRealmTimeOffset): a change to it writes exactly that one float.

#include "tc_catch2.h"
#include "ByteBuffer.h"
#include "UpdateFields.h"
#include <initializer_list>
#include <memory>
#include <vector>

namespace
{
    // UpdateFields.h: TransmogCostMinScalingLevel is UpdateField<uint8, 102, 115>, UiRangedHitModifier is UpdateField<float, 102, 116>
    constexpr uint32 GroupBit = 102;
    constexpr uint32 TransmogCostMinScalingLevelBit = 115;
    constexpr uint32 RangedHitBit = 116;

    std::vector<uint8> WriteActivePlayerUpdate(UF::ActivePlayerData const& fields, std::initializer_list<uint32> bits)
    {
        UF::ActivePlayerData::Mask mask;
        for (uint32 bit : bits)
            mask.Set(bit);

        ByteBuffer buffer;
        fields.WriteUpdate(mask, buffer, nullptr, nullptr, false);
        return std::vector<uint8>(buffer.data(), buffer.data() + buffer.size());
    }
}

TEST_CASE("A changed ranged hit (retail bit 116) writes one float in a Classic ActivePlayerData update", "[ClassicPetSpellPowerUpdate]")
{
    std::unique_ptr<UF::ActivePlayerData> fields = std::make_unique<UF::ActivePlayerData>();

    SECTION("next to a field of the same block, exactly 4 bytes more are written")
    {
        std::vector<uint8> const withRangedHit = WriteActivePlayerUpdate(*fields, { GroupBit, TransmogCostMinScalingLevelBit, RangedHitBit });
        std::vector<uint8> const without = WriteActivePlayerUpdate(*fields, { GroupBit, TransmogCostMinScalingLevelBit });
        CHECK(withRangedHit.size() == without.size() + sizeof(float));
    }
}
