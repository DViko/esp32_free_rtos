#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "sensors/bno055_handler.hpp"

namespace motion::sensors
{

    struct SensorTaskContext
    {
        BNO055Handler* handler;
        QueueHandle_t data_queue;
    };

    void SensorTask(void* parameters);

}