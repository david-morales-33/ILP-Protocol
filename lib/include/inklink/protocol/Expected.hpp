#pragma once

#include <utility>

#include "Result.hpp"

namespace inklink::protocol
{

    template <typename T>
    class Expected
    {
    public:
        Expected(const T &value)
            : m_result(Result::OK),
              m_value(value)
        {
        }

        Expected(T &&value)
            : m_result(Result::OK),
              m_value(std::move(value))
        {
        }

        Expected(Result error)
            : m_result(error)
        {
        }

        bool isOk() const
        {
            return m_result == Result::OK;
        }

        explicit operator bool() const
        {
            return isOk();
        }

        const T &value() const
        {
            return m_value;
        }

        T &value()
        {
            return m_value;
        }

        Result error() const
        {
            return m_result;
        }

    private:
        Result m_result;

        T m_value{};
    };

}