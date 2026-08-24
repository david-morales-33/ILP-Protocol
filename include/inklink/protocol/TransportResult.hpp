#pragma once

namespace inklink::protocol
{
    enum class TransportResult
    {
        SUCCESS = 0,
        BUSY,
        TIMEOUT,
        CHANNEL_UNAVAILABLE,
        INVALID_DESTINATION,
        INVALID_PAYLOAD,
        FAILED
    };
}
