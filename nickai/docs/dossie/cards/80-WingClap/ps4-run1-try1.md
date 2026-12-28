#include <vector>
#include <cmath>
#include <algorithm>

namespace evg {

constexpr float pi = 3.14159265f;

inline std::vector<float> WingClap(int rate, unsigned seed) {
    if (rate <= 0) {
        return std::vector<float>();
    }

    int n = static_cast<int>(1.1f * rate);
    std::vector<float> s(n, 0.0f);

    unsigned h = seed * 2654435761u + 12345u;
    if (h == 0u) {
        h = 1u;
    }

    auto next = [&]() -> float {
        h ^= h << 13;
        h ^= h >> 17;
        h ^= h << 5;
        return static_cast<float>(h >> 8) / 8388608.0f - 1.0f;
    };

    float low = 0.0f;

    for (int k = 0; k < 9; ++k) {
        float start = 0.115f * k;
        float power = 1.0f - 0.09f * k;
    }

    for (int i = 0; i < n; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(rate);

        float x = next();
        low = low + 0.22f * (x - low);

        float sum = 0.0f;
        for (int k = 0; k < 9; ++k) {
            float start = 0.115f * k;
            float power = 1.0f - 0.09f * k;
            float u = t - start;
            if (u >= 0.0f && u < 0.09f) {
                float e = std::min(1.0f, u / 0.004f) * std::exp(-45.0f * u);
                sum += power * e;
            }
        }

        s[i] = sum * (0.75f * low + 0.25f * x);
    }

    float peak = 0.0f;
    for (float v : s) {
        peak = std::max(peak, std::fabs(v));
    }

    if (peak > 0.0f) {
        for (float& v : s) {
            v *= 0.9f / peak;
        }
    }

    return s;
}

} // namespace evg.