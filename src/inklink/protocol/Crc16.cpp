#include "inklink/protocol/Crc16.hpp"

namespace inklink::protocol
{
    uint16_t Crc16::calculate(const ByteBuffer &buffer)
    {
        uint16_t crc = 0xFFFF;
        for (uint8_t byte : buffer)
        {
            crc ^= static_cast<uint16_t>(byte) << 8;
            for (int bit = 0; bit < 8; ++bit)
            {
                if ((crc & 0x8000) != 0)
                {
                    crc = static_cast<uint16_t>((crc << 1) ^ 0x1021);
                }
                else
                {
                    crc = static_cast<uint16_t>(crc << 1);
                }
            }
        }
        return crc;
    }
}
