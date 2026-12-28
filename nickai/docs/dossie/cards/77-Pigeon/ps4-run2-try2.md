```cpp
#pragma once
#include <cmath>

namespace evg {

enum class PigeonDo { Stand, Peck, Walk, Fly };

struct Pigeon {
    float x = 0, y = 0, z = 0, yaw = 0, vx = 0, vy = 0, vz = 0, left = 0, air = 0;
    int count = 0;
    PigeonDo now = PigeonDo::Stand;
};

inline void PigeonStep(Pigeon& s, float dt, unsigned seed, float dangerX, float dangerY, float dangerSpeed) {
    if (dt <= 0.0f) {
        return;
    }
    if (dt > 0.05f) {
        dt = 0.05f;
    }

    float ax = s.x - dangerX;
    float ay = s.y - dangerY;
    float far = std::sqrt(ax * ax + ay * ay);

    if (s.now != PigeonDo::Fly && far < 1.6f + 0.5f * dangerSpeed) {
        s.now = PigeonDo::Fly;
        s.air = 0.0f;
        int own = (static_cast<int>(seed) % 41) - 20;
        float yaw = std::atan2(ay, ax) * (180.0f / 3.14159265f) + static_cast<float>(own);
        s.yaw = yaw;
        float yawRad = yaw * (3.14159265f / 180.0f);
        s.vx = 3.5f * std::cos(yawRad);
        s.vy = 3.5f * std::sin(yawRad);
        s.vz = 2.6f;
    }

    if (s.now == PigeonDo::Fly) {
        s.air += dt;
        s.vx += 2.5f * std::cos(s.yaw * (3.14159265f / 180.0f)) * dt;
        s.vy += 2.5f * std::sin(s.yaw * (3.14159265f / 180.0f)) * dt;
        if (s.air > 1.5f) {
            s.vz = std::max(0.4f, s.vz - 0.6f * dt);
        }
        s.x += s.vx * dt;
        s.y += s.vy * dt;
        s.z += s.vz * dt;
        return;
    }

    s.left -= dt;
    if (s.left <= 0.0f) {
        s.count += 1;
        int pick = (static_cast<int>(seed) + s.count * 7) % 10;
        if (pick < 5) {
            s.now = PigeonDo::Peck;
            s.left = 0.8f + static_cast<float>(static_cast<int>(seed) % 5) * 0.2f;
        } else if (pick <= 6) {
            s.now = PigeonDo::Stand;
            s.left = 1.5f;
        } else {
            s.now = PigeonDo::Walk;
            s.left = 1.2f;
            s.yaw += static_cast<float>((static_cast<int>(seed) + s.count * 13) % 121 - 60);
        }
    }

    if (s.now == PigeonDo::Walk) {
        float yawRad = s.yaw * (3.14159265f / 180.0f);
        s.x += 0.35f * std::cos(yawRad) * dt;
        s.y += 0.35f * std::sin(yawRad) * dt;
    }
}

} // namespace evg
```