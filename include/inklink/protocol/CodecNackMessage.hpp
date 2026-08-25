#pragma once
#include "Expected.hpp"
#include "Types.hpp"

namespace inklink::protocol
{
    struct Nack
    {
        SequenceId sequence{0};
        Result reason{Result::UNKNOWN};
    };
    class CodecNackMessage
    {
    public:
        static Payload encode(const Nack &message);
        static Expected<Nack> decodeNack(const Payload &payload);
    };
}