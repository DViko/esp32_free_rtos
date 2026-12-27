#include "diagnostics/telemetry_task.hpp"
#include "config.hpp"

#include <Arduino.h>
#include <cstdint>

namespace motion::telemetry {

void TelemetryTask(void* parameters) {

    auto* context = static_cast<TelemetryTaskContext*>(parameters);

    if (context == nullptr ||
        context->control_metrics == nullptr) {
        vTaskDelete(nullptr);
        return;
    }

    constexpr std::uint32_t TELEMETRY_PERIOD_MS = 500;

    const TickType_t frequency =
        pdMS_TO_TICKS(TELEMETRY_PERIOD_MS);

    TickType_t last_wake_time = xTaskGetTickCount();

    std::uint32_t previous_cycles =
        context->control_metrics->cycles.load(
            std::memory_order_relaxed
        );

    while (true) {

        vTaskDelayUntil(&last_wake_time, frequency);

        const std::uint32_t current_cycles =
            context->control_metrics->cycles.load(
                std::memory_order_relaxed
            );

        const std::uint32_t cycles =
            current_cycles - previous_cycles;

        previous_cycles = current_cycles;

        Serial.printf(
            "ControlTask | Cycles: %lu / 500 ms | Frequency: %.1f Hz\n",
            static_cast<unsigned long>(cycles),
            static_cast<double>(cycles) * 2.0
        );
    }
}

}