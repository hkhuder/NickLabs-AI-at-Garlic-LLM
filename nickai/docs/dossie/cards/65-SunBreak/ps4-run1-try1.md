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

    if (rain > 0.05ff) {
        s.goal = 0.0f;
        s.left = 20.0f;
    } else {
        if (s.left <= 0.0f) {
            if (s.goal > 0.0f) {
                s.goal = 0.0f;
                s.left = 25.0f + 45.0f * (static_cast<float>(s.rng >> 8) / 16777216.0f);
            } else {
                s.goal = 0.45f + 0.55f * (static_cast<float>(s.rng >> 8) / 16777216.0f);
                s.left = 35.0f + 60.0f * (static_cast<float>(s.rng >> 8) / 16777216.0f);
            }
        }

        float step = (rain > 0.05f) ? (dt / 5.0f) : (dt / 9.0f);
        float move = std::min(step, s.goal - s.sun);
        s.sun += move;
        if (s.sun >= s.goal) {
            s.sun = s.goal;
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