#pragma once

#include <functional>

#include "inklink/protocol/PacketPriority.hpp"
#include "inklink/protocol/TransportAddress.hpp"
#include "inklink/protocol/TransportResult.hpp"
#include "inklink/protocol/Types.hpp"

namespace inklink::protocol
{
    struct SendPolicy
    {
        PacketPriority priority{PacketPriority::CONTROL};
        bool requireAck{false};
        uint8_t repeats{1};
        uint16_t retryIntervalMs{0};
    };

    struct TransportFrame
    {
        TransportAddress source;
        TransportAddress destination;
        protocol::ByteBuffer bytes;
        int8_t rssi{0};
        uint8_t channel{0};
        protocol::Timestamp receivedAt{0};
    };

    struct SendReport
    {
        TransportAddress destination;
        TransportResult result{TransportResult::SUCCESS};
        protocol::Timestamp completedAt{0};
    };

    using ReceiveHandler = std::function<void(const TransportFrame &)>;
    using SendHandler = std::function<void(const SendReport &)>;

    class ITransport
    {
    public:
        virtual ~ITransport() = default;
        virtual TransportResult send(const TransportAddress &address, const protocol::ByteBuffer &bytes, const SendPolicy &policy) = 0;
        virtual TransportResult broadcast(const protocol::ByteBuffer &bytes, const SendPolicy &policy) = 0;
        virtual void poll() = 0;
        virtual void setReceiveHandler(ReceiveHandler handler) = 0;
        virtual void setSendHandler(SendHandler handler) = 0;
    };
}
