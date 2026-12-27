#include "sensors/sensors_task.hpp"
#include "config.hpp"

namespace motion::sensors
{

    void SensorTask(void* parameters)
    {
        auto* context = static_cast<SensorTaskContext*>(parameters);

        if (context == nullptr || context->handler == nullptr || context->data_queue == nullptr)
        {
            vTaskDelete(nullptr);
            return;
        }

        const TickType_t frequency = pdMS_TO_TICKS(SENSOR_PERIOD_MS);
        TickType_t last_wake_time = xTaskGetTickCount();

        while (true)
        {
            vTaskDelayUntil(&last_wake_time, frequency);

            SensorData data{};

            if (context->handler->read(data.orientation))
            {
                xQueueOverwrite(context->data_queue, &data);
            }
        }
    }

} 