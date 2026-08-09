#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace inklink::protocol
{
    using SequenceId = uint16_t;
    using ProtocolVersion = uint8_t;
    using Payload = std::vector<uint8_t>;
    using ByteBuffer = std::vector<uint8_t>;
    using Timestamp = uint64_t;

    constexpr ProtocolVersion PROTOCOL_VERSION = 1;
    constexpr uint16_t PACKET_MAGIC = 0x494C; // "IL"
    constexpr std::size_t PACKET_HEADER_SIZE = 28;
    constexpr std::size_t MAX_PACKET_SIZE = 250;
}
