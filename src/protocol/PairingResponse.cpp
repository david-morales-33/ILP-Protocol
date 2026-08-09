#include "inklink/protocol/PairingResponse.hpp"

namespace inklink::protocol
{
    void PairingResponse::setResponderDeviceId(DeviceId id) { m_responderDeviceId = id; }
    DeviceId PairingResponse::responderDeviceId() const { return m_responderDeviceId; }

    void PairingResponse::setAccepted(bool accepted) { m_accepted = accepted; }
    bool PairingResponse::accepted() const { return m_accepted; }

    void PairingResponse::setNonce(uint32_t nonce) { m_nonce = nonce; }
    uint32_t PairingResponse::nonce() const { return m_nonce; }
}
