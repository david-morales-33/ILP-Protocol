#include "inklink/protocol/CodecDiscoveryRequestMessage.hpp"
#include "inklink/protocol/ByteReader.hpp"
#include "inklink/protocol/ByteWriter.hpp"
#include "inklink/protocol/DeviceId.hpp"

namespace inklink::protocol
{
    Payload DiscoveryRequestCodec::encode(const DiscoveryRequest &message)
    {
        ByteWriter writer;
        writer.writeU64(message.requester.value());
        writer.writeU32(message.nonce);
        return writer.take();
    }

    Expected<DiscoveryRequest> DiscoveryRequestCodec::decodeDiscoveryRequest(const Payload &payload)
    {
        ByteReader reader(payload);
        DiscoveryRequest message;
        uint64_t requester = 0;
        if (!reader.readU64(requester) || !reader.readU32(message.nonce) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.requester = DeviceId(requester);
        return message;
    }
}