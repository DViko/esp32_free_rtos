#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "diagnostics/control_metrics.hpp"

namespace motion::control
{

    struct ControlTaskContext
    {
        QueueHandle_t sensor_queue;
        diagnostics::ControlMetrics* metrics;
    };

    void ControlTask(void* parameters);

}