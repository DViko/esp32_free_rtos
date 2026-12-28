#include "application/bootstrap.hpp"

#include <Arduino.h>

#include "controls/control_task.hpp"
#include "sensors/sensors_task.hpp"
#include "tasks/task_utils.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

namespace motion::application
{
    namespace
    {
        sensors::BNO055Handler bno055;
        sensors::SensorTaskContext sensor_context{};
        TaskHandle_t sensor_task_handle = nullptr;

        QueueHandle_t sensor_queue = nullptr;

        control::ControlTaskContext control_context{};
        TaskHandle_t control_task_handle = nullptr;


        void startupError(const char* message)
        {
            Serial.println(message);

            while (true)
            {
                vTaskDelay(portMAX_DELAY);
            }
        }

        template <typename TaskFunction, typename TaskContext>
        void startTask(
            TaskFunction task_function,
            const tasks::TaskConfig& config,
            TaskContext* context,
            TaskHandle_t* task_handle)
        {
            if (!tasks::createTask(task_function, config, context, task_handle))
            {
                Serial.print("Failed to create ");
                Serial.print(config.name);
                Serial.println("!");
                startupError("Application startup stopped.");
            }

            Serial.print(config.name);
            Serial.println(" started successfully.");
        }
    }

    void initialize()
    {
        Serial.begin(115200);

        sensor_queue = xQueueCreate(
            1,
            sizeof(sensors::SensorData));

        if (sensor_queue == nullptr)
        {
            startupError("Failed to create sensor queue!");
        }

        sensor_context.handler = &bno055;
        sensor_context.data_queue = sensor_queue;

        startTask(
            sensors::SensorTask,
            tasks::SENSOR_TASK_CONFIG,
            &sensor_context,
            &sensor_task_handle);

        control_context.sensor_queue = sensor_queue;

        startTask(
            control::ControlTask,
            tasks::CONTROL_TASK_CONFIG,
            &control_context,
            &control_task_handle);
    }
}
