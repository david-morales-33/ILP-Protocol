#include "inklink/protocol/DeviceId.hpp"

#include <iomanip>
#include <sstream>

namespace inklink::protocol
{
    std::string DeviceId::toString() const
    {
        std::stringstream ss;
        ss << std::uppercase << std::hex << std::setw(16) << std::setfill('0') << m_value;
        return ss.str();
    }
}
