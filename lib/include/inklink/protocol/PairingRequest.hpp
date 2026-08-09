#pragma once

#include <cstdint>

#include "DeviceId.hpp"

namespace inklink::protocol
{
    class PairingRequest
    {
    public:
        PairingRequest() = default;

        void setSourceDeviceId(DeviceId id);
        DeviceId sourceDeviceId() const;

        void setNonce(uint32_t nonce);
        uint32_t nonce() const;

    private:
        DeviceId m_sourceDeviceId{DeviceId::invalid()};
        uint32_t m_nonce{0};
    };
}
