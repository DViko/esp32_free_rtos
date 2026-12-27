#pragma once

#include "diagnostics/control_metrics.hpp"

namespace motion::telemetry
{

    struct TelemetryTaskContext
    {
        const diagnostics::ControlMetrics* control_metrics;
    };

    void TelemetryTask(void* parameters);

}