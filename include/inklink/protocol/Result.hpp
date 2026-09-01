#pragma once

#include <cstdint>

namespace inklink::protocol
{
    enum class Result : uint8_t
    {
        OK = 0,
        INVALID_PACKET,
        INVALID_VERSION,
        INVALID_PACKET_TYPE,
        INVALID_COMMAND,
        INVALID_PAYLOAD,
        BUFFER_TOO_SMALL,
        BUFFER_OVER_FLOW,
        INVALID_CRC,
        DEVICE_NOT_FOUND,
        DEVICE_BUSY,
        NOT_PAIRED,
        ALREADY_PAIRED,
        PAIRING_REJECT,
        SAFETY_STOP,
        TRANSPORT_ERROR,
        STORE_ERROR,
        INTERNAL_ERROR,
        UNKNOWN
    };
}
