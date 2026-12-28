#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"


namespace motion::control
{

    struct ControlTaskContext
    {
        QueueHandle_t sensor_queue;
    };

    void ControlTask(void* parameters);

}