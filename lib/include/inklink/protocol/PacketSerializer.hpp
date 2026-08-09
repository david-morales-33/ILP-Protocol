#pragma once

#include "Expected.hpp"
#include "Packet.hpp"

namespace inklink::protocol
{
    class PacketSerializer
    {
    public:
        static Expected<ByteBuffer> serialize(const Packet &packet);
    };
}
