#include "inklink/protocol/PacketParser.hpp"

#include "inklink/protocol/ByteReader.hpp"
#include "inklink/protocol/Crc16.hpp"

namespace inklink::protocol
{
    static bool isKnownPacketType(PacketType type)
    {
        switch (type)
        {
        case PacketType::DISCOVERY_REQUEST:
        case PacketType::DISCOVERY_RESPONSE:
        case PacketType::PAIRING_REQUEST:
        case PacketType::PAIRING_RESPONSE:
        case PacketType::PAIRING_COMPLETED:
        case PacketType::HEARTBEAT:
        case PacketType::OPERATION:
        case PacketType::ACK:
        case PacketType::NACK:
        case PacketType::DIAGNOSTICS:
            return true;
        default:
            return false;
        }
    }

    Expected<Packet> PacketParser::parse(const ByteBuffer &buffer)
    {
        if (buffer.size() < PACKET_HEADER_SIZE)
        {
            return Result::BUFFER_TOO_SMALL;
        }
        if (buffer.size() > MAX_PACKET_SIZE)
        {
            return Result::BUFFER_OVER_FLOW;
        }

        ByteBuffer crcBuffer = buffer;
        const uint16_t receivedCrc = static_cast<uint16_t>((static_cast<uint16_t>(buffer[PACKET_HEADER_SIZE - 2]) << 8) |
                                                           static_cast<uint16_t>(buffer[PACKET_HEADER_SIZE - 1]));
        crcBuffer[PACKET_HEADER_SIZE - 2] = 0;
        crcBuffer[PACKET_HEADER_SIZE - 1] = 0;
        if (Crc16::calculate(crcBuffer) != receivedCrc)
        {
            return Result::INVALID_CRC;
        }

        ByteReader reader(buffer);
        PacketHeader header;
        uint8_t rawType = 0;
        uint8_t rawPriority = 0;
        uint64_t source = 0;
        uint64_t destination = 0;

        if (!reader.readU16(header.magic) || header.magic != PACKET_MAGIC)
        {
            return Result::INVALID_PACKET;
        }
        if (!reader.readU8(header.protocolVersion) || header.protocolVersion != PROTOCOL_VERSION)
        {
            return Result::INVALID_VERSION;
        }
        if (!reader.readU8(rawType))
        {
            return Result::INVALID_PACKET_TYPE;
        }
        header.type = static_cast<PacketType>(rawType);
        if (!isKnownPacketType(header.type))
        {
            return Result::INVALID_PACKET_TYPE;
        }
        if (!reader.readU8(header.flags) || !reader.readU8(rawPriority))
        {
            return Result::INVALID_PACKET;
        }
        header.priority = static_cast<PacketPriority>(rawPriority);
        if (!reader.readU16(header.sequence) || !reader.readU64(source) || !reader.readU64(destination) || !reader.readU16(header.payloadSize) || !reader.readU16(header.crc16))
        {
            return Result::INVALID_PACKET;
        }

        if (buffer.size() != PACKET_HEADER_SIZE + header.payloadSize)
        {
            return Result::INVALID_PAYLOAD;
        }

        header.source = DeviceId(source);
        header.destination = DeviceId(destination);

        if (!header.source.isValid() || !header.destination.isValid())
        {
            return Result::INVALID_PACKET;
        }

        Payload payload;
        if (!reader.readBytes(header.payloadSize, payload))
        {
            return Result::INVALID_PAYLOAD;
        }

        Packet packet;
        packet.setHeader(header);
        packet.setPayload(payload);
        return packet;
    }
}
