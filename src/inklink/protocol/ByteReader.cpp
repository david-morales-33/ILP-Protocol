#include "inklink/protocol/ByteReader.hpp"

namespace inklink::protocol
{
    ByteReader::ByteReader(const ByteBuffer &buffer)
        : m_buffer(buffer)
    {
    }

    bool ByteReader::readU8(uint8_t &value)
    {
        if (remaining() < 1)
        {
            return false;
        }
        value = m_buffer[m_index++];
        return true;
    }

    bool ByteReader::readBool(bool &value)
    {
        uint8_t raw = 0;
        if (!readU8(raw))
        {
            return false;
        }
        value = raw != 0;
        return true;
    }

    bool ByteReader::readU16(uint16_t &value)
    {
        if (remaining() < 2)
        {
            return false;
        }
        value = static_cast<uint16_t>((static_cast<uint16_t>(m_buffer[m_index]) << 8) |
                                      static_cast<uint16_t>(m_buffer[m_index + 1]));
        m_index += 2;
        return true;
    }

    bool ByteReader::readU32(uint32_t &value)
    {
        if (remaining() < 4)
        {
            return false;
        }
        value = 0;
        for (int i = 0; i < 4; ++i)
        {
            value <<= 8;
            value |= m_buffer[m_index++];
        }
        return true;
    }

    bool ByteReader::readU64(uint64_t &value)
    {
        if (remaining() < 8)
        {
            return false;
        }
        value = 0;
        for (int i = 0; i < 8; ++i)
        {
            value <<= 8;
            value |= m_buffer[m_index++];
        }
        return true;
    }

    bool ByteReader::readString8(std::string &value)
    {
        uint8_t length = 0;
        if (!readU8(length) || remaining() < length)
        {
            return false;
        }
        value.assign(reinterpret_cast<const char *>(&m_buffer[m_index]), length);
        m_index += length;
        return true;
    }

    bool ByteReader::readBytes(std::size_t count, ByteBuffer &bytes)
    {
        if (remaining() < count)
        {
            return false;
        }
        bytes.assign(m_buffer.begin() + static_cast<long>(m_index), m_buffer.begin() + static_cast<long>(m_index + count));
        m_index += count;
        return true;
    }

    bool ByteReader::hasRemaining() const
    {
        return m_index < m_buffer.size();
    }

    std::size_t ByteReader::remaining() const
    {
        return m_buffer.size() - m_index;
    }

    std::size_t ByteReader::position() const
    {
        return m_index;
    }
}
