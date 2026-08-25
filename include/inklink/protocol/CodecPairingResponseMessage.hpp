#pragma once
#include "Types.hpp"
#include "Expected.hpp"
#include "PairingResponse.hpp"

namespace inklink::protocol
{
    class CodecPairingResponseMessage
    {
    private:
        static protocol::Payload encode(const PairingResponse &message);
        static protocol::Expected<PairingResponse> decodePairingResponse(const protocol::Payload &payload);
    };
}