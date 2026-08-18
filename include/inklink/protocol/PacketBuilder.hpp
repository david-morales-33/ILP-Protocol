#pragma once

#include "Expected.hpp"
#include "Packet.hpp"

namespace inklink::protocol
{
    class PacketBuilder
    {
    public:
        PacketBuilder() = default;

        PacketBuilder &type(PacketType type);
        PacketBuilder &priority(PacketPriority priority);
        PacketBuilder &flags(uint8_t flags);
        PacketBuilder &source(DeviceId id);
        PacketBuilder &destination(DeviceId id);
        PacketBuilder &sequence(SequenceId sequence);
        PacketBuilder &payload(const Payload &payload);

        Expected<Packet> build();

    private:
        Packet m_packet;
    };
}
