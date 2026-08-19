#pragma once

#include <cstdint>

namespace inklink::protocol
{
    enum class PacketType : uint8_t
    {
        UNKNOWN = 0x00,
        DISCOVERY = 0x01,
        PAIRING = 0x02,
        HEARTBEAT = 0x03,
        OPERATION = 0x04,
        ACK = 0x05,
        NACK = 0x06,
        DIAGNOSTICS = 0x07
    };
}
