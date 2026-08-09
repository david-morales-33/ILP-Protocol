#pragma once

#include <cstdint>

namespace inklink::protocol
{
    enum PacketFlags : uint8_t
    {
        PacketFlagNone = 0,
        PacketFlagRequiresAck = 1 << 0,
        PacketFlagEncrypted = 1 << 1,
        PacketFlagRepeated = 1 << 2
    };
}
