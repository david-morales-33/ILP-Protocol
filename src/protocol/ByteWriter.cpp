#include "inklink/protocol/ByteWriter.hpp"

namespace inklink::protocol
{
    void ByteWriter::writeU8(uint8_t value)
    {
        m_buffer.push_back(value);
    }

    void ByteWriter::writeBool(bool value)
    {
        writeU8(value ? 1 : 0);
    }

    void ByteWriter::writeU16(uint16_t value)
    {
        m_buffer.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
        m_buffer.push_back(static_cast<uint8_t>(value & 0xFF));
    }

    void ByteWriter::writeU32(uint32_t value)
    {
        for (int i = 3; i >= 0; --i)
        {
            m_buffer.push_back(static_cast<uint8_t>((value >> (i * 8)) & 0xFF));
        }
    }

    void ByteWriter::writeU64(uint64_t value)
    {
        for (int i = 7; i >= 0; --i)
        {
            m_buffer.push_back(static_cast<uint8_t>((value >> (i * 8)) & 0xFF));
        }
    }

    bool ByteWriter::writeString8(const std::string &value)
    {
        if (value.size() > 255)
        {
            return false;
        }

        writeU8(static_cast<uint8_t>(value.size()));
        m_buffer.insert(m_buffer.end(), value.begin(), value.end());
        return true;
    }

    void ByteWriter::writeBytes(const ByteBuffer &bytes)
    {
        m_buffer.insert(m_buffer.end(), bytes.begin(), bytes.end());
    }

    const ByteBuffer &ByteWriter::buffer() const
    {
        return m_buffer;
    }

    ByteBuffer ByteWriter::take()
    {
        return m_buffer;
    }
}
