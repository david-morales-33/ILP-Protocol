#pragma once
#include "Expected.hpp"
#include "Types.hpp"
#include "PairingCompleted.hpp"

namespace inklink::protocol
{
    class CodecPairingCompletedMessage
    {
    public:
        static protocol::Payload encode(const PairingCompleted &message);
        static protocol::Expected<PairingCompleted> decodePairingComplete(const protocol::Payload &payload);
    };
}