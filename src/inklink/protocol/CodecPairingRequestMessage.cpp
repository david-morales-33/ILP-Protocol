#include <inklink/protocol/CodecPairingRequestMessage.hpp>
#include <inklink/protocol/PairingRequest.hpp>
#include <inklink/protocol/ByteReader.hpp>
#include <inklink/protocol/ByteWriter.hpp>

namespace inklink::protocol
{
    protocol::Payload CodecPairingRequestMessage::encode(const PairingRequest &message)
    {
        protocol::ByteWriter writer;
        writer.writeU64(message.sourceDeviceId().value());
        writer.writeU32(message.nonce());
        return writer.take();
    }

    protocol::Expected<PairingRequest> CodecPairingRequestMessage::decodePairingRequest(const protocol::Payload &payload)
    {
        protocol::ByteReader reader(payload);
        PairingRequest message;
        uint64_t source = 0;
        uint32_t nonce = 0;
        if (!reader.readU64(source) || !reader.readU32(nonce) || reader.hasRemaining())
        {
            return protocol::Result::INVALID_PAYLOAD;
        }
        message.setSourceDeviceId(protocol::DeviceId(source));
        message.setNonce(nonce);
        return message;
    }
}