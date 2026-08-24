#pragma once

#include "inklink/protocol/DeviceId.hpp"

namespace inklink::protocol
{
    class IIdentityProvider
    {
    public:
        virtual ~IIdentityProvider() = default;
        virtual protocol::DeviceId deviceId() const = 0;
    };
}
