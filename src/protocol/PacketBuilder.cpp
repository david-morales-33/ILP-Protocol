#include "inklink/protocol/PacketBuilder.hpp"

namespace inklink::protocol
{
    PacketBuilder &PacketBuilder::type(PacketType type)
    {
        auto header = m_packet.getHeader();
        header.type = type;
        m_packet.setHeader(header);
        return *this;
    }

    PacketBuilder &PacketBuilder::priority(PacketPriority priority)
    {
        auto header = m_packet.getHeader();
        header.priority = priority;
        m_packet.setHeader(header);
        return *this;
    }

    PacketBuilder &PacketBuilder::flags(uint8_t flags)
    {
        auto header = m_packet.getHeader();
        header.flags = flags;
        m_packet.setHeader(header);
        return *this;
    }

    PacketBuilder &PacketBuilder::source(DeviceId id)
    {
        auto header = m_packet.getHeader();
        header.source = id;
        m_packet.setHeader(header);
        return *this;
    }

    PacketBuilder &PacketBuilder::destination(DeviceId id)
    {
        auto header = m_packet.getHeader();
        header.destination = id;
        m_packet.setHeader(header);
        return *this;
    }

    PacketBuilder &PacketBuilder::sequence(SequenceId sequence)
    {
        auto header = m_packet.getHeader();
        header.sequence = sequence;
        m_packet.setHeader(header);
        return *this;
    }

    PacketBuilder &PacketBuilder::payload(const Payload &payload)
    {
        m_packet.setPayload(payload);
        return *this;
    }

    Expected<Packet> PacketBuilder::build()
    {
        auto header = m_packet.getHeader();
        const Payload &bytes = m_packet.getPayload();

        if (header.type == PacketType::UNKNOWN)
        {
            return Result::INVALID_PACKET_TYPE;
        }

        if (!header.source.isValid() || !header.destination.isValid())
        {
            return Result::INVALID_PACKET;
        }

        if (bytes.size() > MAX_PACKET_SIZE - PACKET_HEADER_SIZE)
        {
            return Result::BUFFER_OVER_FLOW;
        }

        header.payloadSize = static_cast<uint16_t>(bytes.size());
        m_packet.setHeader(header);
        return m_packet;
    }
}
