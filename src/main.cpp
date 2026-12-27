#include <Arduino.h>

#include "config.hpp"

#include "sensors/sensors_data.hpp"
#include "sensors/sensors_task.hpp"
#include "sensors/bno055_handler.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"


namespace
{
    motion::sensors::BNO055Handler bno055;

    QueueHandle_t sensor_queue = nullptr;

    motion::sensors::SensorTaskContext sensor_context{};

    TaskHandle_t sensor_task_handle = nullptr;

    constexpr uint32_t SENSOR_TASK_STACK_SIZE = 4096;
    constexpr UBaseType_t SENSOR_TASK_PRIORITY = 2;
    constexpr BaseType_t SENSOR_TASK_CORE = 0;

}


void setup()
{
    Serial.begin(115200);

    sensor_queue = xQueueCreate(1, sizeof(motion::sensors::SensorData));

    if (sensor_queue == nullptr)
    {
        Serial.println("ERROR: Failed to create sensor queue!");

        while (true)
        {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    sensor_context.handler = &bno055;
    sensor_context.data_queue = sensor_queue;

    const BaseType_t result = xTaskCreatePinnedToCore
    (
        motion::sensors::SensorTask,
        "SensorTask",
        SENSOR_TASK_STACK_SIZE,
        &sensor_context,
        SENSOR_TASK_PRIORITY,
        &sensor_task_handle,
        SENSOR_TASK_CORE
    );

    if (result != pdPASS)
    {
        Serial.println("ERROR: Failed to create SensorTask!");

        vQueueDelete(sensor_queue);
        sensor_queue = nullptr;

        while (true)
        {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    Serial.println("SensorTask started successfully.");
}


void loop()
{
    constexpr TickType_t TELEMETRY_PERIOD_MS = 500;

    static TickType_t last_wake_time = xTaskGetTickCount();

    // Периодический запуск вывода.
    vTaskDelayUntil(
        &last_wake_time,
        pdMS_TO_TICKS(TELEMETRY_PERIOD_MS)
    );

    motion::sensors::SensorData data{};

    // Получаем последний снимок, не удаляя его из очереди.
    if (xQueuePeek(sensor_queue, &data, 0) == pdTRUE)
    {
        Serial.printf(
            "Orientation | Roll: %.2f | Pitch: %.2f | Yaw: %.2f\n",
            data.orientation.roll,
            data.orientation.pitch,
            data.orientation.yaw
        );
    }
}