#include <inklink/protocol/CodecAckMessage.hpp>
#include <inklink/protocol/ByteWriter.hpp>
#include <inklink/protocol/ByteReader.hpp>

namespace inklink::protocol
{
    protocol::Payload CodecAckMessage::encode(const Ack &message)
    {
        protocol::ByteWriter writer;
        writer.writeU16(message.sequence);
        writer.writeU8(static_cast<uint8_t>(message.result));
        return writer.take();
    }

    protocol::Expected<Ack> CodecAckMessage::decodeAck(const protocol::Payload &payload)
    {
        protocol::ByteReader reader(payload);
        Ack message;
        uint8_t result = 0;
        if (!reader.readU16(message.sequence) || !reader.readU8(result) || reader.hasRemaining())
        {
            return protocol::Result::INVALID_PAYLOAD;
        }
        message.result = static_cast<protocol::Result>(result);
        return message;
    }
}