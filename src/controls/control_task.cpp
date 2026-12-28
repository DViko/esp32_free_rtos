#include "config.hpp"
#include "controls/control_task.hpp"
#include "sensors/sensors_task.hpp"


namespace motion::control
{

    void ControlTask(void* parameters)
    {

        auto* context = static_cast<ControlTaskContext*>(parameters);

        if (context == nullptr || context->sensor_queue == nullptr)
        {
            vTaskDelete(nullptr);
            return;
        }

        const TickType_t frequency = pdMS_TO_TICKS(CONTROL_PERIOD_MS);

        TickType_t last_wake_time = xTaskGetTickCount();

        while (true) {

            vTaskDelayUntil(&last_wake_time, frequency);

            motion::sensors::SensorData sensor_data{};

            if (xQueuePeek(context->sensor_queue, &sensor_data, 0) == pdTRUE) {

                // TODO: Control calculations
            }
        }
    }

}