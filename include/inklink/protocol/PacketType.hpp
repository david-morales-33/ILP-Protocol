#pragma once

#include <cstdint>

namespace inklink::protocol
{
    enum class PacketType : uint8_t
    {
        UNKNOWN = 0x00,
        DISCOVERY_REQUEST = 0x01,
        DISCOVERY_RESPONSE = 0x02,
        PAIRING_REQUEST = 0x03,
        PAIRING_RESPONSE = 0x04,
        PAIRING_COMPLETE = 0x05,
        HEARTBEAT = 0x06,
        OPERATION = 0x07,
        ACK = 0x08,
        NACK = 0x09,
        DIAGNOSTICS = 0x0A
    };
}
