#pragma once
#include "Types.hpp"
#include "Expected.hpp"

namespace inklink::protocol
{
    struct Ack
    {
        SequenceId sequence{0};
        Result result{Result::OK};
    };

    class CodecAckMessage
    {
    public:
        static Payload encode(const Ack &message);
        static Expected<Ack> decodeAck(const Payload &payload);
    };
}