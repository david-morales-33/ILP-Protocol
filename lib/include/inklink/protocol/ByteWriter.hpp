#pragma once

#include <string>

#include "Types.hpp"

namespace inklink::protocol
{
    class ByteWriter
    {
    public:
        void writeU8(uint8_t value);
        void writeBool(bool value);
        void writeU16(uint16_t value);
        void writeU32(uint32_t value);
        void writeU64(uint64_t value);
        bool writeString8(const std::string &value);
        void writeBytes(const ByteBuffer &bytes);

        const ByteBuffer &buffer() const;
        ByteBuffer take();

    private:
        ByteBuffer m_buffer;
    };
}
