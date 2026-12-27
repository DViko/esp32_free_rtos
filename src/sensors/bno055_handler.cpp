#include "sensors/bno055_handler.hpp"

namespace motion::sensors
{

    bool BNO055Handler::read(OrientationData& data)
    {
        data.roll  = 2.5f;
        data.pitch = -1.3f;
        data.yaw   = 45.0f;

        return true;
    }

}