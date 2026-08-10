#include "inklink/protocol/Packet.hpp"

namespace inklink::protocol
{
    void Packet::clear()
    {
        m_header = PacketHeader{};
        m_payload.clear();
    }

    void Packet::setHeader(const PacketHeader &header)
    {
        m_header = header;
    }

    const PacketHeader &Packet::getHeader() const
    {
        return m_header;
    }

    void Packet::setPayload(const Payload &payload)
    {
        m_payload = payload;
        m_header.payloadSize = static_cast<uint16_t>(payload.size());
    }

    const Payload &Packet::getPayload() const
    {
        return m_payload;
    }
}
