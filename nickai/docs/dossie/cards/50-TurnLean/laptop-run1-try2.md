```cpp
#pragma once

#include <cmath>
#include <numbers>

namespace evg {

struct TurnLean {
    float roll = 0.0f;
    float last = 0.0f;
    bool known = false;
};

inline float StepLean(TurnLean& s, float dt, float yaw, float speed) {
    if (!s.known) {
        s.known = true;
        s.last = yaw;
        return s.roll;
    }
    if (dt <= 0.0f) {
        return s.roll;
    }
    float d = std::remainder(yaw - s.last, 360.0f);
    s.last = yaw;
    float rate = d / dt;
    if (rate > 240.0f) rate = 240.0f;
    if (rate < -240.0f) rate = -240.0f;
    float goal = 0.8f * std::atan(speed * (rate * (std::numbers::pi / 180.0f)) / 9.81f);
    if (goal > 14.0f) goal = 14.0f;
    if (goal < -14.0f) goal = -14.0f;
    s.roll += (goal - s.roll) * (1.0f - std::exp(-6.0f * dt));
    return s.roll;
}

} // namespace evg

```