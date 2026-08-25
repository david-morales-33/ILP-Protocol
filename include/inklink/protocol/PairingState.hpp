#pragma once

#include <cstdint>

namespace inklink::protocol
{

    enum class PairingState : uint8_t
    {
        NOT_PAIRED = 0,
        PAIRING,
        PAIRED,
        FAILED
    };

}