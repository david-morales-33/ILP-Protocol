#pragma once
#include "Types.hpp"
#include "DeviceId.hpp"
#include "Version.hpp"
#include "Expected.hpp"

namespace inklink::protocol
{

    enum class PairingMode : uint8_t
    {
        CLOSED = 0,
        PARING_WINDOW = 1,
        PHYSICAL_CONFIRMATION_REQUERID = 2
    };

    struct DiscoveryResponse
    {
        DeviceId temporaryId{DeviceId::invalid()};
        std::string deviceType;
        std::string manufacturer;
        std::string model;
        Version firmwareVersion;
        uint8_t batteryLevel{0};
        PairingMode pairingMode{PairingMode::CLOSED};
    };

    class CodecDiscoveryResponseMessage
    {

    public:
        static Payload encode(const DiscoveryResponse &message);
        static Expected<DiscoveryResponse> decodeDiscoveryResponse(const Payload &payload);
    };

}