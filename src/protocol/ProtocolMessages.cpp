#include "inklink/protocol/ProtocolMessages.hpp"

#include "inklink/protocol/ByteReader.hpp"
#include "inklink/protocol/ByteWriter.hpp"

namespace inklink::protocol
{

    Payload ProtocolCodec::encode(const DiscoveryRequest &message)
    {
        ByteWriter writer;
        writer.writeU64(message.requester.value());
        writer.writeU32(message.nonce);
        return writer.take();
    }

    Expected<DiscoveryRequest> ProtocolCodec::decodeDiscoveryRequest(const Payload &payload)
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

    Payload ProtocolCodec::encode(const DiscoveryResponse &message)
    {
        ByteWriter writer;
        writer.writeU64(message.temporaryId.value());
        writer.writeU64(message.capabilities);
        writer.writeString8(message.manufacturer);
        writer.writeString8(message.model);
        writer.writeU8(message.firmwareVersion.major());
        writer.writeU8(message.firmwareVersion.minor());
        writer.writeU8(message.firmwareVersion.patch());
        writer.writeU8(message.batteryLevel);
        writer.writeU8(static_cast<uint8_t>(message.pairingMode));
        return writer.take();
    }

    Expected<DiscoveryResponse> ProtocolCodec::decodeDiscoveryResponse(const Payload &payload)
    {
        ByteReader reader(payload);
        DiscoveryResponse message;
        uint64_t temporaryId = 0;
        uint8_t deviceType = 0;
        uint8_t major = 0;
        uint8_t minor = 0;
        uint8_t patch = 0;
        uint8_t pairingMode = 0;
        if (!reader.readU64(temporaryId) || !reader.readU8(deviceType) || !reader.readU64(message.capabilities) || !reader.readString8(message.manufacturer) || !reader.readString8(message.model) || !reader.readU8(major) || !reader.readU8(minor) || !reader.readU8(patch) || !reader.readU8(message.batteryLevel) || !reader.readU8(pairingMode) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.temporaryId = DeviceId(temporaryId);
        message.firmwareVersion = Version(major, minor, patch);
        message.pairingMode = static_cast<PairingMode>(pairingMode);
        return message;
    }

    Payload ProtocolCodec::encode(const PairingRequest &message)
    {
        ByteWriter writer;
        writer.writeU64(message.sourceDeviceId().value());
        writer.writeU32(message.nonce());
        return writer.take();
    }

    Expected<PairingRequest> ProtocolCodec::decodePairingRequest(const Payload &payload)
    {
        ByteReader reader(payload);
        PairingRequest message;
        uint64_t source = 0;
        uint32_t nonce = 0;
        if (!reader.readU64(source) || !reader.readU32(nonce) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.setSourceDeviceId(DeviceId(source));
        message.setNonce(nonce);
        return message;
    }

    Payload ProtocolCodec::encode(const PairingResponse &message)
    {
        ByteWriter writer;
        writer.writeU64(message.responderDeviceId().value());
        writer.writeBool(message.accepted());
        writer.writeU32(message.nonce());
        return writer.take();
    }

    Expected<PairingResponse> ProtocolCodec::decodePairingResponse(const Payload &payload)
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

    Payload ProtocolCodec::encode(const PairingComplete &message)
    {
        ByteWriter writer;
        writer.writeU64(message.deviceId().value());
        writer.writeBool(message.success());
        writer.writeU32(message.nonce());
        return writer.take();
    }

    Expected<PairingComplete> ProtocolCodec::decodePairingComplete(const Payload &payload)
    {
        ByteReader reader(payload);
        PairingComplete message;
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

    Payload ProtocolCodec::encode(const Heartbeat &message)
    {
        ByteWriter writer;
        writer.writeU64(message.deviceId.value());
        writer.writeU8(message.batteryLevel);
        writer.writeU16(message.latencyMs);
        writer.writeU64(message.timestamp);
        return writer.take();
    }

    Expected<Heartbeat> ProtocolCodec::decodeHeartbeat(const Payload &payload)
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

    Payload ProtocolCodec::encode(const Ack &message)
    {
        ByteWriter writer;
        writer.writeU16(message.sequence);
        writer.writeU8(static_cast<uint8_t>(message.result));
        return writer.take();
    }

    Expected<Ack> ProtocolCodec::decodeAck(const Payload &payload)
    {
        ByteReader reader(payload);
        Ack message;
        uint8_t result = 0;
        if (!reader.readU16(message.sequence) || !reader.readU8(result) || reader.hasRemaining())
        {
            return Result::INVALID_PAYLOAD;
        }
        message.result = static_cast<Result>(result);
        return message;
    }

    Payload ProtocolCodec::encode(const Nack &message)
    {
        ByteWriter writer;
        writer.writeU16(message.sequence);
        writer.writeU8(static_cast<uint8_t>(message.reason));
        return writer.take();
    }

    Expected<Nack> ProtocolCodec::decodeNack(const Payload &payload)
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
