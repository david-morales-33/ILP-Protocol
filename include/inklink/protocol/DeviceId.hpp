#pragma once

#include <cstdint>
#include <string>

namespace inklink::protocol
{
    class DeviceId
    {
    public:
        constexpr DeviceId() = default;

        constexpr explicit DeviceId(uint64_t value)
            : m_value(value)
        {
        }

        constexpr uint64_t value() const
        {
            return m_value;
        }

        constexpr bool isValid() const
        {
            return m_value != 0;
        }

        std::string toString() const;

        static constexpr DeviceId invalid()
        {
            return DeviceId(0);
        }

        constexpr bool operator==(const DeviceId &other) const
        {
            return m_value == other.m_value;
        }

        constexpr bool operator!=(const DeviceId &other) const
        {
            return !(*this == other);
        }

        constexpr bool operator<(const DeviceId &other) const
        {
            return m_value < other.m_value;
        }

    private:
        uint64_t m_value{0};
    };
}
