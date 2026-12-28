```cpp
#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

namespace evg {

inline float DoorToneSample(float t) {
    float value = 0.0f;
    const float pi = 3.14159265358979f;
    for (int k = 0; k < 3; ++k) {
        float start = 0.28f * k;
        float end = start + 0.16f;
        if (t >= start && t < end) {
            float x = t - start;
            float env = std::min(1.0f, std::min(x, 0.16f - x) / 0.008f);
            float v = 0.35f * env * (std::sin(2.0f * pi * 1250.0f * x) + 0.25f * std::sin(2.0f * pi * 2500.0f * x));
            value = v;
        }
    }
    return value;
}

inline std::vector<float> DoorTone(int sampleRate) {
    int n = int(0.8 * sampleRate + 0.5);
    std::vector<float> result(n);
    for (int i = 0; i < n; ++i) {
        result[i] = DoorToneSample(static_cast<float>(i) / static_cast<float>(sampleRate));
    }
    return result;
}

} // namespace evg
```