#pragma once

#include "Expected.hpp"
#include "Packet.hpp"

namespace inklink::protocol
{
    class PacketParser
    {
    public:
        static Expected<Packet> parse(const ByteBuffer &buffer);
    };
}
