```cpp
#pragma once

#include <cmath>
#include <limits>

namespace evg {

struct Point3 { float x = 0, y = 0, z = 0; };
struct CabinHit { int seat = -1; bool head = false; float along = 0; float damage = 0; };

inline float dot(const Point3& a, const Point3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float len(const Point3& a) {
    return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

CabinHit Through(const Point3& p, const Point3& d, const Point3* hips, int count, float belt, float damage) {
    CabinHit result;
    result.seat = -1;
    result.head = false;
    result.along = 0;
    result.damage = 0;

    float left = damage * (p.z > belt ? 0.85f : 0.35f);

    if (count == 0) {
        return result;
    }

    int best_seat = -1;
    int best_k = 0;
    float best_u = 0.0f;

    for (int i = 0; i < count; ++i) {
        float min_dist = std::numeric_limits<float>::infinity();
        int chosen_k = 0;
        float chosen_u = 0.0f;

        for (int k = 0; k <= 12; ++k) {
            Point3 s_k = {hips[i].x, hips[i].y, hips[i].z + 0.06f * k};
            Point3 diff = {s_k.x - p.x, s_k.y - p.y, s_k.z - p.z};
            float u = dot(diff, d);
            if (u < 0) continue;
            Point3 diff2 = {p.x + d.x * u - s_k.x, p.y + d.y * u - s_k.y, p.z + d.z * u - s_k.z};
            float dist = len(diff2);
            if (dist < min_dist) {
                min_dist = dist;
                chosen_k = k;
                chosen_u = u;
            }
        }

        if (min_dist < (chosen_k >= 9 ? 0.13f : 0.22f)) {
            if (best_seat == -1 || chosen_u < best_u) {
                best_seat = i;
                best_k = chosen_k;
                best_u = chosen_u;
            }
        }
    }

    if (best_seat == -1) {
        return result;
    }

    result.seat = best_seat;
    result.head = best_k >= 9;
    result.along = best_u;
    result.damage = left * (result.head ? 3.0f : 1.0f);
    return result;
}

} // namespace evg
```