#pragma once

#include <cstdint>

#include "DeviceId.hpp"

namespace inklink::protocol
{
    class PairingResponse
    {
    public:
        PairingResponse() = default;

        void setResponderDeviceId(DeviceId id);
        DeviceId responderDeviceId() const;

        void setAccepted(bool accepted);
        bool accepted() const;

        void setNonce(uint32_t nonce);
        uint32_t nonce() const;

    private:
        DeviceId m_responderDeviceId{DeviceId::invalid()};
        bool m_accepted{false};
        uint32_t m_nonce{0};
    };
}
