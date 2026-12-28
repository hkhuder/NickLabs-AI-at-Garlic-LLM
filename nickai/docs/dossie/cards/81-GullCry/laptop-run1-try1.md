```cpp
#pragma once

#include <vector>
#include <cmath>
#include <algorithm>

namespace evg {

inline std::vector<float> GullCry(int rate, unsigned seed) {
    if (rate <= 0) {
        return std::vector<float>();
    }

    const float pi = 3.14159265f;
    int calls = 3 + static_cast<int>(seed % 3);
    float tone = 0.92f + 0.16f * static_cast<float>((seed / 3) % 10) / 9.0f;
    float gap = 0.42f;

    int n = static_cast<int>((calls * gap + 0.1f) * rate);
    std::vector<float> s(n, 0.0f);

    for (int k = 0; k < calls; ++k) {
        int begin = static_cast<int>(k * gap * rate);
        float len = 0.34f - 0.03f * static_cast<float>(k);
        int count = static_cast<int>(len * rate);
        float phase = 0.0f;

        for (int j = 0; j < count; ++j) {
            if (begin + j >= n) {
                break;
            }
            float u = static_cast<float>(j) / static_cast<float>(count);
            float f;
            if (u < 0.25f) {
                f = 900.0f + 700.0f * (u / 0.25f);
            } else {
                f = 1600.0f - 750.0f * ((u - 0.25f) / 0.75f);
            }
            phase += 2.0f * pi * f * tone / rate;
            float v = std::sin(phase) + 0.55f * std::sin(2.0f * phase) + 0.35f * std::sin(3.0f * phase) + 0.15f * std::sin(4.0f * phase);
            float e = std::min(1.0f, u / 0.08f) * std::min(1.0f, (1.0f - u) / 0.35f);
            s[begin + j] = v * e * (1.0f - 0.12f * static_cast<float>(k));
        }
    }

    float peak = 0.0f;
    for (float v : s) {
        peak = std::fmaxf(peak, std::fabs(v));
    }
    if (peak > 0.0f) {
        for (float& v : s) {
            v *= 0.8f / peak;
        }
    }

    return s;
}

} // namespace evg
```