The issue was that after moving the sun towards the goal, the code incorrectly set `s.sun` to `s.goal` whenever it was greater than or equal to the goal. This caused the sun to jump to the goal even when it had only moved a small amount, exceeding the allowed step size. The fix removes this incorrect assignment and only clamps the sun value to stay within [0, 1].

```cpp
#pragma once
#include <cmath>

namespace evg {

struct SunState {
    float sun = 0.0f;
    float goal = 0.0f;
    float left = 0.0f;
    unsigned rng = 1u;
};

inline void SunBreak(SunState& s, float dt, float rain) {
    if (dt <= 0.0f) {
        return;
    }

    s.left -= dt;

    if (rain > 0.05f) {
        s.goal = 0.0f;
        s.left = 20.0f;
    } else {
        if (s.left <= 0.0f) {
            if (s.goal > 0.0f) {
                s.goal = 0.0f;
                if (s.rng == 0u) s.rng = 1u;
                s.rng ^= s.rng << 13;
                s.rng ^= s.rng >> 17;
                s.rng ^= s.rng << 5;
                float u = static_cast<float>(s.rng >> 8) / 16777216.0f;
                s.left = 25.0f + 45.0f * u;
            } else {
                if (s.rng == 0u) s.rng = 1u;
                s.rng ^= s.rng << 13;
                s.rng ^= s.rng >> 17;
                s.rng ^= s.rng << 5;
                float u1 = static_cast<float>(s.rng >> 8) / 16777216.0f;
                s.goal = 0.45f + 0.55f * u1;

                if (s.rng == 0u) s.rng = 1u;
                s.rng ^= s.rng << 13;
                s.rng ^= s.rng >> 17;
                s.rng ^= s.rng << 5;
                float u2 = static_cast<float>(s.rng >> 8) / 16777216.0f;
                s.left = 35.0f + 60.0f * u2;
            }
        }

        float step = (rain > 0.05f) ? (dt / 5.0f) : (dt / 9.0f);
        float diff = s.goal - s.sun;
        float dist = std::fabs(diff);
        float move = std::min(step, dist);
        if (diff > 0.0f) {
            s.sun += move;
        } else {
            s.sun -= move;
        }
        if (s.sun < 0.0f) {
            s.sun = 0.0f;
        }
        if (s.sun > 1.0f) {
            s.sun = 1.0f;
        }
    }
}

} // namespace evg
```