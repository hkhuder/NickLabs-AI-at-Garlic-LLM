```cpp
#pragma once

#include <cmath>
#include <algorithm>

namespace evg {

struct Shake { float trauma = 0; float time = 0; };
struct ShakeOut { float pitch, yaw, roll; };

inline void Hit(Shake& s, float deltaV) {
    s.trauma = std::min(1.0f, s.trauma + deltaV / 14.0f);
}

inline ShakeOut Update(Shake& s, float dt) {
    s.time += dt;
    s.trauma = std::max(0.0f, s.trauma - dt * 1.1f);
    float k = s.trauma * s.trauma;
    ShakeOut o;
    o.pitch = 3.0f * k * std::sin(s.time * 31.0f);
    o.yaw = 2.2f * k * std::sin(s.time * 27.0f + 1.3f);
    o.roll = 3.5f * k * std::sin(s.time * 23.0f + 2.1f);
    return o;
}

} // namespace evg
```