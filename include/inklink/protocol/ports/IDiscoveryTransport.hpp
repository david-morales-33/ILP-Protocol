#pragma once

#include "inklink/protocol/Types.hpp"
#include "inklink/protocol/ports/ITransport.hpp"

namespace inklink::protocol
{
    class IDiscoveryTransport
    {
    public:
        virtual ~IDiscoveryTransport() = default;
        virtual TransportResult broadcastDiscovery(const ByteBuffer &bytes, const SendPolicy &policy) = 0;
        virtual void setDiscoveryHandler(ReceiveHandler handler) = 0;
    };
}
