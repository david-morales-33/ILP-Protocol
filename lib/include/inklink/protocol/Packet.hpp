#pragma once

#include "PacketHeader.hpp"

namespace inklink::protocol
{
    class Packet
    {
    public:
        Packet() = default;

        void clear();
        void setHeader(const PacketHeader &header);
        const PacketHeader &getHeader() const;
        void setPayload(const Payload &payload);
        const Payload &getPayload() const;

    private:
        PacketHeader m_header;
        Payload m_payload;
    };
}
