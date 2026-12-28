#include <Arduino.h>

#include "application/bootstrap.hpp"

#include "freertos/FreeRTOS.h"

void setup()
{
    motion::application::initialize();
}


void loop()
{
    vTaskDelay(pdMS_TO_TICKS(1000));
}