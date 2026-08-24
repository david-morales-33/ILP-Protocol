#pragma once

#include <cstdint>

namespace inklink::protocol
{
    class IRandomGenerator
    {
    public:
        virtual ~IRandomGenerator() = default;
        virtual uint32_t nextU32() = 0;
        virtual uint64_t nextU64() = 0;
    };
}
