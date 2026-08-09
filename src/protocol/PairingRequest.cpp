#include "inklink/protocol/PairingRequest.hpp"

namespace inklink::protocol
{
    void PairingRequest::setSourceDeviceId(DeviceId id) { m_sourceDeviceId = id; }
    DeviceId PairingRequest::sourceDeviceId() const { return m_sourceDeviceId; }

    void PairingRequest::setNonce(uint32_t nonce) { m_nonce = nonce; }
    uint32_t PairingRequest::nonce() const { return m_nonce; }
}
