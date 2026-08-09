#include "inklink/protocol/PacketSerializer.hpp"

#include "inklink/protocol/ByteWriter.hpp"
#include "inklink/protocol/Crc16.hpp"

namespace inklink::protocol
{
    Expected<ByteBuffer> PacketSerializer::serialize(const Packet &packet)
    {
        const PacketHeader &header = packet.getHeader();
        const Payload &payload = packet.getPayload();

        if (header.magic != PACKET_MAGIC)
        {
            return Result::INVALID_PACKET;
        }
        if (header.protocolVersion != PROTOCOL_VERSION)
        {
            return Result::INVALID_VERSION;
        }
        if (header.type == PacketType::UNKNOWN)
        {
            return Result::INVALID_PACKET_TYPE;
        }
        if (!header.source.isValid() || !header.destination.isValid())
        {
            return Result::INVALID_PACKET;
        }
        if (payload.size() > MAX_PACKET_SIZE - PACKET_HEADER_SIZE)
        {
            return Result::BUFFER_OVER_FLOW;
        }

        ByteWriter writer;
        writer.writeU16(header.magic);
        writer.writeU8(header.protocolVersion);
        writer.writeU8(static_cast<uint8_t>(header.type));
        writer.writeU8(header.flags);
        writer.writeU8(static_cast<uint8_t>(header.priority));
        writer.writeU16(header.sequence);
        writer.writeU64(header.source.value());
        writer.writeU64(header.destination.value());
        writer.writeU16(static_cast<uint16_t>(payload.size()));
        writer.writeU16(0);
        writer.writeBytes(payload);

        ByteBuffer bytes = writer.take();
        const uint16_t crc = Crc16::calculate(bytes);
        bytes[PACKET_HEADER_SIZE - 2] = static_cast<uint8_t>((crc >> 8) & 0xFF);
        bytes[PACKET_HEADER_SIZE - 1] = static_cast<uint8_t>(crc & 0xFF);
        return bytes;
    }
}
