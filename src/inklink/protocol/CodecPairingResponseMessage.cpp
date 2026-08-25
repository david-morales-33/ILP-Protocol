#include <inklink/protocol/CodecPairingResponseMessage.hpp>
#include <inklink/protocol/PairingResponse.hpp>
#include <inklink/protocol/ByteReader.hpp>
#include <inklink/protocol/ByteWriter.hpp>
#include <inklink/protocol/Expected.hpp>
#include <inklink/protocol/Types.hpp>

namespace inklink::protocol
{
    Payload CodecPairingResponseMessage::encode(const PairingResponse &message)
    {
        ByteWriter writer;
        writer.writeU64(message.responderDeviceId().value());
        writer.writeBool(message.accepted());
        writer.writeU32(message.nonce());
        return writer.take();
    }

    Expected<PairingResponse> CodecPairingResponseMessage::decodePairingResponse(const Payload &payload)
    {
        ByteReader reader(payload);
        PairingResponse message;
        uint64_t responder = 0;
        bool accepted = false;
        uint32_t nonce = 0;
        if (!reader.readU64(responder) || !reader.readBool(accepted) || !reader.readU32(nonce) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.setResponderDeviceId(DeviceId(responder));
        message.setAccepted(accepted);
        message.setNonce(nonce);
        return message;
    }
}