#pragma once

#include <cstdint>

namespace inklink::protocol
{
    enum class PacketPriority : uint8_t
    {
        BULK = 0x00,
        CONTROL = 0x01,
        REALTIME = 0X02,
        CRITICAL = 0X03
    };
}
