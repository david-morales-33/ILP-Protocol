#pragma once

#include <string>

#include "DeviceId.hpp"
#include "Expected.hpp"
#include "PairingComplete.hpp"
#include "PairingRequest.hpp"
#include "PairingResponse.hpp"
#include "Result.hpp"
#include "Types.hpp"
#include "Version.hpp"

namespace inklink::protocol
{
    enum class PairingMode : uint8_t
    {
        Closed = 0,
        PairingWindow = 1,
        PhysicalConfirmationRequired = 2
    };

    struct DiscoveryRequest
    {
        DeviceId requester{DeviceId::invalid()};
        uint32_t nonce{0};
    };

    struct DiscoveryResponse
    {
        DeviceId temporaryId{DeviceId::invalid()};
        uint64_t capabilities{0};
        std::string manufacturer;
        std::string model;
        Version firmwareVersion;
        uint8_t batteryLevel{0};
        PairingMode pairingMode{PairingMode::Closed};
    };

    struct Heartbeat
    {
        DeviceId deviceId{DeviceId::invalid()};
        uint8_t batteryLevel{0};
        uint16_t latencyMs{0};
        Timestamp timestamp{0};
    };

    struct Ack
    {
        SequenceId sequence{0};
        Result result{Result::OK};
    };

    struct Nack
    {
        SequenceId sequence{0};
        Result reason{Result::UNKNOWN};
    };

    class ProtocolCodec
    {
    public:

        static Payload encode(const DiscoveryRequest &message);
        static Expected<DiscoveryRequest> decodeDiscoveryRequest(const Payload &payload);

        static Payload encode(const DiscoveryResponse &message);
        static Expected<DiscoveryResponse> decodeDiscoveryResponse(const Payload &payload);

        static Payload encode(const PairingRequest &message);
        static Expected<PairingRequest> decodePairingRequest(const Payload &payload);

        static Payload encode(const PairingResponse &message);
        static Expected<PairingResponse> decodePairingResponse(const Payload &payload);

        static Payload encode(const PairingComplete &message);
        static Expected<PairingComplete> decodePairingComplete(const Payload &payload);

        static Payload encode(const Heartbeat &message);
        static Expected<Heartbeat> decodeHeartbeat(const Payload &payload);

        static Payload encode(const Ack &message);
        static Expected<Ack> decodeAck(const Payload &payload);

        static Payload encode(const Nack &message);
        static Expected<Nack> decodeNack(const Payload &payload);
    };
}
