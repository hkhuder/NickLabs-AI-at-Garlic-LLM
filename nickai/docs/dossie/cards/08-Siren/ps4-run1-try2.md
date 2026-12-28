```cpp
#pragma once

#include <cmath>

namespace evg {

constexpr float pi = 3.14159265358979323846f;

enum class SirenMode { Wail, Yelp };

struct SirenState {
    float phase = 0.0f;
    float time = 0.0f;
};

inline float SirenPitch(SirenMode m, float t) {
    float P = (m == SirenMode::Wail) ? 5.0f : 0.3f;
    float x = 0.5f - 0.5f * std::cos(2.0f * pi * t / P);
    return 600.0f + 750.0f * x;
}

inline float NextSample(SirenState& s, SirenMode m, float rate) {
    float P = (m == SirenMode::Wail) ? 5.0f : 0.3f;
    float f = SirenPitch(m, s.time);
    float y = 0.8f * std::sin(2.0f * pi * s.phase) + 0.2f * std::sin(4.0f * pi * s.phase);
    s.phase += f / rate;
    while (s.phase >= 1.0f) {
        s.phase -= 1.0f;
    }
    s.time += 1.0f / rate;
    if (s.time >= P) {
        s.time -= P;
    }
    return y;
}

} // namespace evg
```