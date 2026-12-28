```cpp
#pragma once

#include <cmath>

namespace evg {

struct Spot {
    float along = 0.0f;
    float back = 0.0f;
    float turn = 0.0f;
};

inline Spot WaitSpot(int place, unsigned seed) {
    unsigned h = seed * 2654435761u + 77u;
    if (h == 0u) {
        h = 1u;
    }

    auto next = [&]() -> float {
        h ^= h << 13;
        h ^= h >> 17;
        h ^= h << 5;
        return static_cast<float>(h >> 8) / 16777216.0f;
    };

    float a = next();
    float b = next();
    float c = next();

    int row = place % 2;
    int col = place / 2;

    float along = 0.9f + 0.95f * static_cast<float>(col) + 0.45f * static_cast<float>(row) + 0.3f * (a - 0.5f);
    float back = 0.9f + 0.85f * static_cast<float>(row) + 0.25f * b;
    float turn = 70.0f * (c - 0.5f);

    if (place > 0 && (seed % 3u) == 0u) {
        turn = (row == 0) ? 180.0f : 0.0f;
    }

    return Spot{along, back, turn};
}

} // namespace evg
```