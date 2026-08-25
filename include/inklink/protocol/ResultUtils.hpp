#pragma once

#include "Result.hpp"

namespace inklink::protocol
{

    class ResultUtils
    {
    public:
        static const char *toString(Result result);
    };

}