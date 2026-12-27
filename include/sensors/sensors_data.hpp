#pragma once

namespace motion::sensors
{
    struct OrientationData
    {
        float roll{0.0f};
        float pitch{0.0f};
        float yaw{0.0f};
    };

    struct SensorData
    {
        OrientationData orientation{};
    };
}