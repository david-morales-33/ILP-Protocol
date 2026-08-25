#include <inklink/protocol/CodecDiscoveryResponseMessage.hpp>
#include <inklink/protocol/Expected.hpp>
#include <inklink/protocol/ByteWriter.hpp>
#include <inklink/protocol/ByteReader.hpp>

namespace inklink::protocol
{
    Payload CodecDiscoveryResponseMessage::encode(const DiscoveryResponse &message)
    {
        ByteWriter writer;
        writer.writeU64(message.temporaryId.value());
        writer.writeString8(message.deviceType);
        writer.writeString8(message.manufacturer);
        writer.writeString8(message.model);
        writer.writeU8(message.firmwareVersion.major());
        writer.writeU8(message.firmwareVersion.minor());
        writer.writeU8(message.firmwareVersion.patch());
        writer.writeU8(message.batteryLevel);
        writer.writeU8(static_cast<uint8_t>(message.pairingMode));
        return writer.take();
    }

    Expected<DiscoveryResponse> CodecDiscoveryResponseMessage::decodeDiscoveryResponse(const Payload &payload)
    {
        ByteReader reader(payload);
        DiscoveryResponse message;
        uint64_t temporaryId = 0;
        uint8_t major = 0;
        uint8_t minor = 0;
        uint8_t patch = 0;
        uint8_t pairingMode = 0;
        if (!reader.readU64(temporaryId) || !reader.readString8(message.deviceType) || !reader.readString8(message.manufacturer) || !reader.readString8(message.model) || !reader.readU8(major) || !reader.readU8(minor) || !reader.readU8(patch) || !reader.readU8(message.batteryLevel) || !reader.readU8(pairingMode) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.temporaryId = DeviceId(temporaryId);
        message.firmwareVersion = Version(major, minor, patch);
        message.pairingMode = static_cast<PairingMode>(pairingMode);
        return message;
    }
}