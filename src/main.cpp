#include <Arduino.h>

#include "config.hpp"

#include "sensors/sensors_data.hpp"
#include "sensors/sensors_task.hpp"
#include "sensors/bno055_handler.hpp"

#include "controls/control_task.hpp"

#include "tasks/task_utils.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#include "esp_heap_caps.h"

#include "diagnostics/control_metrics.hpp"
#include "diagnostics/telemetry_task.hpp"


namespace
{
    motion::sensors::BNO055Handler bno055;
    motion::sensors::SensorTaskContext sensor_context{};
    TaskHandle_t sensor_task_handle = nullptr;

    QueueHandle_t sensor_queue = nullptr;

    motion::diagnostics::ControlMetrics control_metrics{};
    motion::control::ControlTaskContext control_context{};
    TaskHandle_t control_task_handle = nullptr;

    motion::telemetry::TelemetryTaskContext telemetry_context{};
    TaskHandle_t telemetry_task_handle = nullptr;


    void startupError(const char* message)
    {
        Serial.println(message);

        while (true)
        {
            vTaskDelay(portMAX_DELAY);
        }
    }
}


void setup()
{
    Serial.begin(115200);


    sensor_queue = xQueueCreate(1, sizeof(motion::sensors::SensorData));

    if (sensor_queue == nullptr)
    {
        startupError("Failed to create sensor queue!");
    }



    sensor_context.handler = &bno055;
    sensor_context.data_queue = sensor_queue;


    if (!motion::tasks::createTask(
            motion::sensors::SensorTask,
            motion::tasks::SENSOR_TASK_CONFIG,
            &sensor_context,
            &sensor_task_handle
        ))
    {
        startupError("Failed to create SensorTask!");
    }

    Serial.println("SensorTask started successfully.");



    control_context.sensor_queue = sensor_queue;
    control_context.metrics = &control_metrics;


    if (!motion::tasks::createTask(
            motion::control::ControlTask,
            motion::tasks::CONTROL_TASK_CONFIG,
            &control_context,
            &control_task_handle
        ))
    {
        startupError("Failed to create ControlTask!");
    }

    Serial.println("ControlTask started successfully.");


    telemetry_context.control_metrics = &control_metrics;

    if (!motion::tasks::createTask(
            motion::telemetry::TelemetryTask,
            motion::tasks::TELEMETRY_TASK_CONFIG,
            &telemetry_context,
            &telemetry_task_handle
        ))
    {
        startupError("Failed to create TelemetryTask!");
    }

    Serial.println("TelemetryTask started successfully.");
}


void loop()
{
    vTaskDelay(pdMS_TO_TICKS(1000));
}