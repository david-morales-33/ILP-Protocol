#pragma once
#include <cstdint>
#include <string>

namespace inklink::protocol
{

    class Version
    {
    public:
        constexpr Version() = default;

        constexpr Version(
            uint8_t major,
            uint8_t minor,
            uint8_t patch)
            : m_major(major),
              m_minor(minor),
              m_patch(patch)
        {
        }

        constexpr uint8_t major() const
        {
            return m_major;
        }

        constexpr uint8_t minor() const
        {
            return m_minor;
        }

        constexpr uint8_t patch() const
        {
            return m_patch;
        }

        std::string toString() const;

        constexpr bool operator==(const Version &other) const
        {
            return m_major == other.m_major &&
                   m_minor == other.m_minor &&
                   m_patch == other.m_patch;
        }

        constexpr bool operator!=(const Version &other) const
        {
            return !(*this == other);
        }

        constexpr bool operator<(const Version &other) const
        {
            return (m_major != other.m_major ? m_major < other.m_major : m_minor != other.m_minor ? m_minor < other.m_minor
                                                                                                  : m_patch < other.m_patch);
        }

        constexpr bool operator>(const Version &other) const
        {
            return other < *this;
        }

        constexpr bool operator<=(const Version &other) const
        {
            return !(*this > other);
        }

        constexpr bool operator>=(const Version &other) const
        {
            return !(*this < other);
        }

    private:
        uint8_t m_major{0};
        uint8_t m_minor{0};
        uint8_t m_patch{0};
    };

}