#pragma once

#include <cstdint>

#include "DeviceId.hpp"
#include "PacketFlags.hpp"
#include "PacketPriority.hpp"
#include "PacketType.hpp"
#include "Types.hpp"

namespace inklink::protocol
{
    struct PacketHeader
    {
        uint16_t magic = PACKET_MAGIC;
        ProtocolVersion protocolVersion = PROTOCOL_VERSION;
        PacketType type = PacketType::UNKNOWN;
        uint8_t flags = PacketFlagNone;
        PacketPriority priority = PacketPriority::CONTROL;
        SequenceId sequence = 0;
        DeviceId source = DeviceId::invalid();
        DeviceId destination = DeviceId::invalid();
        uint16_t payloadSize = 0;
        uint16_t crc16 = 0;
    };
}
