```cpp
#pragma once

#include <cmath>

namespace evg {

inline unsigned Next01(unsigned &rng) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return static_cast<float>(rng >> 8) / 16777216.0f;
}

struct Gaze {
    unsigned rng = 1;
    float yaw = 0;
    float pitch = 0;
    float goalYaw = 0;
    float goalPitch = 0;
    float left = 0;
};

inline Gaze MakeGaze(unsigned seed) {
    unsigned rng = seed * 2654435761u + 1u;
    if (rng == 0u) {
        rng = 1u;
    }
    Gaze g;
    g.rng = rng;
    g.left = 3.0f * Next01(g.rng);
    return g;
}

inline float Next01(Gaze& g) {
    return Next01(g.rng);
}

inline void StepGaze(Gaze& g, float dt, float windowSide) {
    if (dt <= 0.0f) {
        return;
    }
    g.left -= dt;
    if (g.left <= 0.0f) {
        float a = Next01(g.rng);
        float b = Next01(g.rng);
        float c = Next01(g.rng);
        if (a < 0.45f) {
            g.goalYaw = (b - 0.5f) * 12.0f;
            g.goalPitch = -3.0f + 4.0f * c;
        } else if (a < 0.75f) {
            g.goalYaw = windowSide * (35.0f + 30.0f * b);
            g.goalPitch = -4.0f + 6.0f * c;
        } else {
            g.goalYaw = (b - 0.5f) * 8.0f;
            g.goalPitch = -24.0f - 8.0f * c;
        }
        g.left = 2.5f + 6.0f * Next01(g.rng);
    }
    float k = 1.0f - std::exp(-3.5f * dt);
    g.yaw += (g.goalYaw - g.yaw) * k;
    g.pitch += (g.goalPitch - g.pitch) * k;
}

} // namespace evg
```