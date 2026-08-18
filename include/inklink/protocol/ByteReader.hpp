#pragma once

#include <string>

#include "inklink/protocol/Types.hpp"

namespace inklink::protocol
{
    class ByteReader
    {
    public:
        explicit ByteReader(const ByteBuffer &buffer);

        bool readU8(uint8_t &value);
        bool readBool(bool &value);
        bool readU16(uint16_t &value);
        bool readU32(uint32_t &value);
        bool readU64(uint64_t &value);
        bool readString8(std::string &value);
        bool readBytes(std::size_t count, ByteBuffer &bytes);

        bool hasRemaining() const;
        std::size_t remaining() const;
        std::size_t position() const;

    private:
        const ByteBuffer &m_buffer;
        std::size_t m_index{0};
    };
}
