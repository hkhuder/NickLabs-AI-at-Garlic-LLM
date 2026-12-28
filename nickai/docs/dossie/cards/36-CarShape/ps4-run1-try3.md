```cpp
#pragma once

#include <cmath>

namespace evg {

struct Ray3 { float px = 0, py = 0, pz = 0, dx = 1, dy = 0, dz = 0; };
struct CarShape { float back = -2.2f, front = 2.2f, half = 0.9f, floor = 0.15f, belt = 0.95f, roof = 1.45f; float cabinBack = -1.6f, cabinFront = 0.9f, slope = 0.6f; };

float Meet(const CarShape& c, const Ray3& r) {
    const float k = c.slope / (c.roof - c.belt);

    float distLower = -1.0f;
    float enter = 0.0f, leave = 1e9f;
    bool lowerMet = true;
    const float planesLower[6][4] = {
        {1.0f, 0.0f, 0.0f, c.front},
        {-1.0f, 0.0f, 0.0f, -c.back},
        {0.0f, 1.0f, 0.0f, c.half},
        {0.0f, -1.0f, 0.0f, c.half},
        {0.0f, 0.0f, 1.0f, c.belt},
        {0.0f, 0.0f, -1.0f, -c.floor}
    };
    for (int i = 0; i < 6; ++i) {
        float a = planesLower[i][0], b = planesLower[i][1], cc = planesLower[i][2], e = planesLower[i][3];
        float n = a * r.dx + b * r.dy + cc * r.dz;
        float s = e - (a * r.px + b * r.py + cc * r.pz);
        if (std::fabs(n) < 1e-7f) {
            if (s < 0.0f) {
                lowerMet = false;
                break;
            }
        } else {
            float t = s / n;
            if (n < 0.0f) {
                enter = std::max(enter, t);
            } else {
                leave = std::min(leave, t);
            }
        }
    }
    if (lowerMet && enter <= leave) {
        distLower = enter;
    }

    float distCabin = -1.0f;
    float enterC = 0.0f, leaveC = 1e9f;
    bool cabinMet = true;
    const float planesCabin[6][4] = {
        {0.0f, 1.0f, 0.0f, 0.9f * c.half},
        {0.0f, -1.0f, 0.0f, 0.9f * c.half},
        {0.0f, 0.0f, 1.0f, c.roof},
        {0.0f, 0.0f, -1.0f, -c.belt},
        {1.0f, 0.0f, k, c.cabinFront + k * c.belt},
        {-1.0f, 0.0f, k, -c.cabinBack + k * c.belt}
    };
    for (int i = 0; i < 6; ++i) {
        float a = planesCabin[i][0], b = planesCabin[i][1], cc = planesCabin[i][2], e = planesCabin[i][3];
        float n = a * r.dx + b * r.dy + cc * r.dz;
        float s = e - (a * r.px + b * r.py + cc * r.pz);
        if (std::fabs(n) < 1e-7f) {
            if (s < 0.0f) {
                cabinMet = false;
                break;
            }
        } else {
            float t = s / n;
            if (n < 0.0f) {
                enterC = std::max(enterC, t);
            } else {
                leaveC = std::min(leaveC, t);
            }
        }
    }
    if (cabinMet && enterC <= leaveC) {
        distCabin = enterC;
    }

    if (distLower == -1.0f && distCabin == -1.0f) return -1.0f;
    if (distLower == -1.0f) return distCabin;
    if (distCabin == -1.0f) return distLower;
    return std::min(distLower, distCabin);
}

} // namespace evg
```