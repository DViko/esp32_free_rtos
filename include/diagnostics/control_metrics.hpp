#pragma once

#include <atomic>
#include <cstdint>

namespace motion::diagnostics
{

    struct ControlMetrics
    {
        std::atomic<std::uint32_t> cycles{0};
    };

}