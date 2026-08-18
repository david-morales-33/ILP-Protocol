#pragma once

#include <cstdint>

#include "DeviceId.hpp"

namespace inklink::protocol
{
    class PairingComplete
    {
    public:
        PairingComplete() = default;

        void setDeviceId(DeviceId id);
        DeviceId deviceId() const;

        void setSuccess(bool success);
        bool success() const;

        void setNonce(uint32_t nonce);
        uint32_t nonce() const;

    private:
        DeviceId m_deviceId{DeviceId::invalid()};
        bool m_success{false};
        uint32_t m_nonce{0};
    };
}
