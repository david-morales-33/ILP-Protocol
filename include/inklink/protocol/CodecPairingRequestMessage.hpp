#pragma once
#include "Expected.hpp"
#include "Types.hpp"
#include "PairingRequest.hpp"

namespace inklink::protocol
{

    class CodecPairingRequestMessage
    {
    public:
        static protocol::Payload encode(const PairingRequest &message);
        static protocol::Expected<PairingRequest> decodePairingRequest(const protocol::Payload &payload);
    };
}