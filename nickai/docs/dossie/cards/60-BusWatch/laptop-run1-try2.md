```cpp
#pragma once

#include <algorithm>
#include <cmath>

namespace evg {

inline float BusWatch(unsigned seed, float waited) {
    if (waited <= 0.0f) {
        return 0.0f;
    }

    float impatience = waited / 60.0f;
    if (impatience > 1.0f) {
        impatience = 1.0f;
    }

    float period = 16.0f - 9.0f * impatience;
    float look = 1.6f + static_cast<float>(seed % 5) * 0.3f;
    float c = waited + static_cast<float>(seed % 13);
    c = c - static_cast<float>(std::floor(c / period)) * period;

    if (c >= look) {
        return 0.0f;
    }

    float x = std::min({c / 0.4f, (look - c) / 0.4f, 1.0f});
    return x * x * (3.0f - 2.0f * x);
}

} // namespace evg
```