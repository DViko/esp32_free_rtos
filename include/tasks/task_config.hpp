#pragma once

#include <cstdint>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace motion::tasks {

    struct TaskConfig
    {
        const char* name;
        uint32_t stack_size;
        UBaseType_t priority;
        BaseType_t core;
    };

    inline constexpr TaskConfig SENSOR_TASK_CONFIG{
        "SensorTask", 4096, 2, 0
    };

    inline constexpr TaskConfig CONTROL_TASK_CONFIG{
        "ControlTask", 4096, 3, 1
    };

    inline constexpr TaskConfig TELEMETRY_TASK_CONFIG{
        "TelemetryTask", 4096, 1, 0
    };

}