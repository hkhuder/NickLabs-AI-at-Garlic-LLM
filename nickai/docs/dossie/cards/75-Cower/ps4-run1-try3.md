```cpp
#pragma once

#include <cmath>

namespace evg {

struct Cower {
    float left = 0;
    float down = 0;
    bool done = false;
};

inline bool CowerStep(Cower& s, float dt, unsigned seed, float distance, bool fleeing, float courage) {
    if (dt < 0) {
        dt = 0;
    }
    if (dt > 0.1f) {
        dt = 0.1f;
    }

    if (!fleeing) {
        s.left = 0;
        s.done = false;
    } else if (fleeing && !s.done) {
        s.done = true;
        if (distance < 9 && courage < 0.75f && (seed % 5) < 3) {
            s.left = 1.2f + (static_cast<float>(seed % 11)) * 0.2f;
        }
    }

    if (s.left > 0) {
        s.left -= dt;
        if (s.left < 0) {
            s.left = 0;
        }
    }

    float target = (s.left > 0.35f) ? 1.0f : 0.0f;
    float step = (target > s.down) ? 5.0f * dt : 2.8f * dt;
    if (s.down < target) {
        s.down += step;
        if (s.down > target) {
            s.down = target;
        }
    } else if (s.down > target) {
        s.down -= step;
        if (s.down < target) {
            s.down = target;
        }
    }

    return s.left > 0;
}

} // namespace evg

```