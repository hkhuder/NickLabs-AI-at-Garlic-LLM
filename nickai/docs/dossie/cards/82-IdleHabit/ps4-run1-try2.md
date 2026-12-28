```cpp
#pragma once

#include <cmath>

namespace evg {

struct Habit {
    int kind = 0;
    float weight = 0, x = 0, y = 0, z = 0, headPitch = 0, headYaw = 0;
    bool left = false;
};

inline unsigned mix(unsigned a) {
    a ^= a >> 16;
    a *= 2246822519u;
    a ^= a >> 13;
    a *= 3266489917u;
    a ^= a >> 16;
    return a;
}

inline float smooth(float v) {
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return v * v * (3.0f - 2.0f * v);
}

inline Habit IdleHabit(float clock, unsigned seed) {
    const float pi = 3.14159265f;
    
    float period = 11.0f + static_cast<float>(seed % 9);
    float shifted = clock + static_cast<float>(seed % 97) * 0.31f;
    int n = static_cast<int>(std::floor(shifted / period));
    float local = shifted - static_cast<float>(n) * period;
    
    unsigned r = mix(static_cast<unsigned>(seed) * 31u + static_cast<unsigned>(n) * 2654435761u);
    int kind = 1 + static_cast<int>(r % 5);
    
    if ((r / 7) % 3 == 0) {
        return Habit();
    }
    
    float length;
    switch (kind) {
        case 1: length = 2.6f; break;
        case 2: length = 2.2f; break;
        case 3: length = 1.8f; break;
        case 4: length = 3.2f; break;
        case 5: length = 2.4f; break;
        default: length = 0.0f; break;
    }
    
    if (local > length) {
        return Habit();
    }
    
    float u = local / length;
    float up = smooth(u / 0.25f);
    float down = smooth((1.0f - u) / 0.25f);
    float w = std::min(up, down);
    
    Habit h;
    h.kind = kind;
    h.weight = w;
    
    switch (kind) {
        case 1:
            h.left = true;
            h.x = 0.30f;
            h.y = -0.02f;
            h.z = 1.22f;
            h.headPitch = -24.0f * w;
            h.headYaw = -10.0f * w;
            break;
        case 2:
            h.left = false;
            h.x = -0.02f + 0.015f * std::sin(2.0f * pi * 3.5f * local);
            h.y = 0.06f;
            h.z = 1.70f + 0.02f * std::sin(2.0f * pi * 3.5f * local);
            h.headPitch = -8.0f * w;
            h.headYaw = 6.0f * w;
            break;
        case 3:
            h.left = false;
            h.x = 0.20f;
            h.y = -0.10f;
            h.z = 1.30f - 0.10f * u;
            h.headPitch = -14.0f * w;
            h.headYaw = 0.0f;
            break;
        case 4:
            h.left = false;
            h.x = 0.16f;
            h.y = -0.14f;
            h.z = 1.56f;
            h.headPitch = -10.0f * w + 3.0f * std::sin(2.0f * pi * 2.0f * local) * w;
            h.headYaw = 0.0f;
            break;
        case 5:
            h.left = false;
            h.x = 0.0f;
            h.y = 0.0f;
            h.z = 0.0f;
            h.headPitch = 8.0f * w * std::sin(2.0f * pi * u);
            h.headYaw = 28.0f * w * std::sin(2.0f * pi * u);
            h.weight = 0.0f;
            break;
    }
    
    return h;
}

} // namespace evg
```