#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace inklink::protocol
{
    class TransportAddress
    {
    public:
        static constexpr std::size_t Size = 6;
        using Address = std::array<uint8_t, Size>;

        TransportAddress() = default;
        explicit TransportAddress(const Address &address);

        const Address &value() const;
        bool isBroadcast() const;
        bool isValid() const;
        std::string toString() const;

        static TransportAddress broadcast();

        bool operator==(const TransportAddress &other) const;
        bool operator!=(const TransportAddress &other) const;

    private:
        Address m_address{};
    };
}
