#include <inklink/protocol/CodecNackMessage.hpp>
#include <inklink/protocol/ByteReader.hpp>
#include <inklink/protocol/ByteWriter.hpp>
#include <inklink/protocol/Expected.hpp>
#include <inklink/protocol/Types.hpp>

namespace inklink::protocol
{
    Payload CodecNackMessage::encode(const Nack &message)
    {
        ByteWriter writer;
        writer.writeU16(message.sequence);
        writer.writeU8(static_cast<uint8_t>(message.reason));
        return writer.take();
    }

    Expected<Nack> CodecNackMessage::decodeNack(const Payload &payload)
    {
        ByteReader reader(payload);
        Nack message;
        uint8_t reason = 0;
        if (!reader.readU16(message.sequence) || !reader.readU8(reason) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.reason = static_cast<Result>(reason);
        return message;
    }
}