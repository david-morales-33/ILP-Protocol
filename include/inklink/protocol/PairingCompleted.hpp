#pragma once

#include <cstdint>

#include "DeviceId.hpp"

namespace inklink::protocol
{
    class PairingCompleted
    {
    public:
        PairingCompleted() = default;

        void setDeviceId(protocol::DeviceId id);
        protocol::DeviceId deviceId() const;

        void setSuccess(bool success);
        bool success() const;

        void setNonce(uint32_t nonce);
        uint32_t nonce() const;

    private:
        protocol::DeviceId m_deviceId{protocol::DeviceId::invalid()};
        bool m_success{false};
        uint32_t m_nonce{0};
    };
}