#include <inklink/protocol/CodecHeartbeatMessage.hpp>
#include <inklink/protocol/Types.hpp>
#include <inklink/protocol/Expected.hpp>
#include <inklink/protocol/ByteReader.hpp>
#include <inklink/protocol/ByteWriter.hpp>

namespace inklink::protocol
{
    Payload CodecHeartbeatMessage::encode(const Heartbeat &message)
    {
        ByteWriter writer;
        writer.writeU64(message.deviceId.value());
        writer.writeU8(message.batteryLevel);
        writer.writeU16(message.latencyMs);
        writer.writeU64(message.timestamp);
        return writer.take();
    }

    Expected<Heartbeat> CodecHeartbeatMessage::decodeHeartbeat(const Payload &payload)
    {
        ByteReader reader(payload);
        Heartbeat message;
        uint64_t deviceId = 0;
        if (!reader.readU64(deviceId) || !reader.readU8(message.batteryLevel) || !reader.readU16(message.latencyMs) || !reader.readU64(message.timestamp) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.deviceId = DeviceId(deviceId);
        return message;
    }
}