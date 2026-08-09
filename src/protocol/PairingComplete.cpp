#include "inklink/protocol/PairingComplete.hpp"

namespace inklink::protocol
{
    void PairingComplete::setDeviceId(DeviceId id) { m_deviceId = id; }
    DeviceId PairingComplete::deviceId() const { return m_deviceId; }

    void PairingComplete::setSuccess(bool success) { m_success = success; }
    bool PairingComplete::success() const { return m_success; }

    void PairingComplete::setNonce(uint32_t nonce) { m_nonce = nonce; }
    uint32_t PairingComplete::nonce() const { return m_nonce; }
}
