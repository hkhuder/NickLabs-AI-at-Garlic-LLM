```cpp
#pragma once

#include <cmath>

namespace evg {

struct Governor {
    float scale = 1.0f;
    float slow = 0.0f;
    float calm = 0.0f;
};

inline float Update(Governor& g, float frameMs, float dt) {
    if (frameMs > 34.5f) {
        g.slow += dt;
        g.calm = 0.0f;
    } else if (frameMs < 29.0f) {
        g.calm += dt;
        g.slow = 0.0f;
    } else {
        g.slow = 0.0f;
        g.calm = 0.0f;
    }

    if (g.slow >= 2.0f) {
        g.scale -= 0.1f;
        g.slow = 0.0f;
    }

    if (g.calm >= 8.0f) {
        g.scale += 0.05f;
        g.calm = 0.0f;
    }

    if (g.scale < 0.4f) g.scale = 0.4f;
    if (g.scale > 1.0f) g.scale = 1.0f;

    return g.scale;
}

inline int Scaled(int wanted, float scale, int least) {
    int result = static_cast<int>(std::lround(static_cast<float>(wanted) * scale));
    if (result < least) result = least;
    if (result > wanted) result = wanted;
    return result;
}

} // namespace evg
```