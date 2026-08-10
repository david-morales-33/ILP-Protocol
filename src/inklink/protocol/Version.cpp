#include "inklink/protocol/Version.hpp"

namespace inklink::protocol
{

    std::string Version::toString() const
    {
        return std::to_string(m_major) +
               "." +
               std::to_string(m_minor) +
               "." +
               std::to_string(m_patch);
    }

}