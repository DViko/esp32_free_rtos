#pragma once

#include "sensors_data.hpp"

namespace motion::sensors
{

    class BNO055Handler
    {
        public:
            bool read(OrientationData& data);
    };

}