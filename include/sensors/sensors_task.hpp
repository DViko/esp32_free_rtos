#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"


namespace motion::sensors
{
    struct OrientationData
    {
        float roll{0.0f};
        float pitch{0.0f};
        float yaw{0.0f};
    };

    class BNO055Handler
    {
        public:
            bool read(OrientationData& data);
    };

    struct SensorTaskContext
    {
        BNO055Handler* handler;
        QueueHandle_t data_queue;
    };

    struct SensorData
    {
        OrientationData orientation{};
    };
 

    void SensorTask(void* parameters);

}