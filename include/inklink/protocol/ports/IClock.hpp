#pragma once

#include "inklink/protocol/Types.hpp"

namespace inklink::protocol
{
    class IClock
    {
    public:
        virtual ~IClock() = default;
        virtual Timestamp now() const = 0;
    };
}
