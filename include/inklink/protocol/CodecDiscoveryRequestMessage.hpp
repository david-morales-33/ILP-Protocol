#pragma once
#include "DeviceId.hpp"
#include "Types.hpp"
#include "Expected.hpp"

namespace inklink::protocol
{

    struct DiscoveryRequest
    {
        protocol::DeviceId requester{protocol::DeviceId::invalid()};
        uint32_t nonce{0};
    };

    class DiscoveryRequestCodec
    {
    public:
        static protocol::Payload encode(const DiscoveryRequest &message);
        static protocol::Expected<DiscoveryRequest> decodeDiscoveryRequest(const protocol::Payload &payload);
    };

}