```cpp
#pragma once

#include <cmath>

namespace evg {

struct PairSpot {
    float side = 0.0f;
    float back = 0.0f;
    float speed = 0.0f;
    float headYaw = 0.0f;
    bool talking = false;
};

inline PairSpot PairWalk(float clock, float walkSpeed, float freeWidth, float gapBehind, unsigned seed) {
    const float pi = 3.14159265f;
    int sgn = (seed % 2 == 1) ? 1 : -1;
    float want = 0.62f + 0.02f * (seed % 9);
    float t = (freeWidth - 1.1f) / 0.6f;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    float w = t * t * (3.0f - 2.0f * t);
    float side = static_cast<float>(sgn) * want * w;
    float back = 1.1f * (1.0f - w) + 0.08f * std::sin(2.0f * pi * clock / 7.0f + static_cast<float>(seed % 13));
    float c = (gapBehind - back) * 0.8f;
    if (c < -0.5f) c = -0.5f;
    if (c > 0.7f) c = 0.7f;
    float speed = walkSpeed + c;
    if (speed < 0.0f) speed = 0.0f;
    int period = 14 + (seed % 7);
    float x = clock + static_cast<float>(seed % 31) * 0.7f;
    float local = x - std::floor(x / period) * period;
    bool talking = (w > 0.5f) && (local < period * 0.6f);
    float headYaw = 0.0f;
    if (talking) {
        float u = local / (period * 0.6f);
        float s = std::sin(pi * u);
        headYaw = -static_cast<float>(sgn) * 38.0f * s * s * (0.6f + 0.4f * std::sin(2.0f * pi * local / 3.1f));
    }
    return PairSpot{side, back, speed, headYaw, talking};
}

} // namespace evg
```