#include <inklink/protocol/CodecPairingCompletedMessage.hpp>
#include <inklink/protocol/PairingCompleted.hpp>
#include <inklink/protocol/ByteReader.hpp>
#include <inklink/protocol/ByteWriter.hpp>
#include <inklink/protocol/Types.hpp>
#include <inklink/protocol/Expected.hpp>

namespace inklink::protocol
{
    Payload CodecPairingCompletedMessage::encode(const PairingCompleted &message)
    {
        ByteWriter writer;
        writer.writeU64(message.deviceId().value());
        writer.writeBool(message.success());
        writer.writeU32(message.nonce());
        return writer.take();
    }

    Expected<PairingCompleted> CodecPairingCompletedMessage::decodePairingComplete(const Payload &payload)
    {
        ByteReader reader(payload);
        PairingCompleted message;
        uint64_t id = 0;
        bool success = false;
        uint32_t nonce = 0;
        if (!reader.readU64(id) || !reader.readBool(success) || !reader.readU32(nonce) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.setDeviceId(DeviceId(id));
        message.setSuccess(success);
        message.setNonce(nonce);
        return message;
    }
}