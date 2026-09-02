#pragma once
#include "Expected.hpp"
#include "Types.hpp"
#include "DeviceId.hpp"

namespace inklink::protocol
{
    struct Heartbeat
    {
        DeviceId deviceId{DeviceId::invalid()};
        uint8_t batteryLevel{0};
        uint16_t latencyMs{0};
        Timestamp timestamp{0};
    };

    class CodecHeartbeatMessage
    {
    public:
        static Payload encode(const Heartbeat &message);
        static Expected<Heartbeat> decodeHeartbeat(const Payload &payload);
    };
}