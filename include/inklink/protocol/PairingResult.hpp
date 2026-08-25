#pragma once

namespace inklink::protocol
{

    enum class PairingResult
    {
        SUCCESS,
        ALREADY_PAIRED,
        INVALID_DEVICE,
        TIMEOUT,
        CANCELLED,
        FAILED
    };

}