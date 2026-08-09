#pragma once

#include "Types.hpp"

namespace inklink::protocol
{
    class Crc16
    {
    public:
        static uint16_t calculate(const ByteBuffer &buffer);
    };
}
