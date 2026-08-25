#include <inklink/protocol/TransportAddress.hpp>

#include <iomanip>
#include <sstream>

namespace inklink::protocol
{
    TransportAddress::TransportAddress(const Address &address)
        : m_address(address)
    {
    }

    const TransportAddress::Address &TransportAddress::value() const
    {
        return m_address;
    }

    bool TransportAddress::isBroadcast() const
    {
        for (uint8_t value : m_address)
        {
            if (value != 0xFF)
            {
                return false;
            }
        }
        return true;
    }

    bool TransportAddress::isValid() const
    {
        bool anyNonZero = false;
        for (uint8_t value : m_address)
        {
            anyNonZero = anyNonZero || value != 0;
        }
        return anyNonZero;
    }

    std::string TransportAddress::toString() const
    {
        std::stringstream ss;
        for (std::size_t i = 0; i < m_address.size(); ++i)
        {
            if (i > 0)
            {
                ss << ":";
            }
            ss << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(m_address[i]);
        }
        return ss.str();
    }

    TransportAddress TransportAddress::broadcast()
    {
        return TransportAddress(Address{{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}});
    }

    bool TransportAddress::operator==(const TransportAddress &other) const
    {
        return m_address == other.m_address;
    }

    bool TransportAddress::operator!=(const TransportAddress &other) const
    {
        return !(*this == other);
    }
}
