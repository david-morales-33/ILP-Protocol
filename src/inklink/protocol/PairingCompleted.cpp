#include <inklink/protocol/PairingCompleted.hpp>

namespace inklink::protocol
{
    void PairingCompleted::setDeviceId(DeviceId id) { m_deviceId = id; }
    DeviceId PairingCompleted::deviceId() const { return m_deviceId; }

    void PairingCompleted::setSuccess(bool success) { m_success = success; }
    bool PairingCompleted::success() const { return m_success; }

    void PairingCompleted::setNonce(uint32_t nonce) { m_nonce = nonce; }
    uint32_t PairingCompleted::nonce() const { return m_nonce; }
}