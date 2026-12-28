#include <cmath>

namespace evg {

struct Puff { float alpha = 0, radius = 0, back = 0, up = 0, side = 0; };

inline Puff Exhaust(float age, float throttle, float carSpeed, float windSide, unsigned seed) {
    float life = 1.6f + 0.1f * (static_cast<float>(seed % 6u));
    if (age < 0.0f || age >= life) {
        return Puff{};
    }
    float u = age / life;
    float th = throttle;
    if (th < 0.0f) th = 0.0f;
    if (th > 1.0f) th = 1.0f;
    float thin = 1.0f - carSpeed / 9.0f;
    if (thin < 0.0f) thin = 0.0f;
    if (thin > 1.0f) thin = 1.0f;
    float in = age / 0.12f;
    if (in > 1.0f) in = 1.0f;
    float alpha = (0.10f + 0.22f * th) * thin * in * (1.0f - u) * (1.0f - u);
    float radius = 0.05f + 0.34f * std::sqrt(u) * (1.0f + 0.3f * th);
    float v0 = 1.2f + 2.0f * th;
    float back = v0 / 1.8f * (1.0f - std::exp(-1.8f * age));
    float up = 0.16f * age * age + 0.02f * static_cast<float>(seed % 4u) * age;
    float side = windSide * (age - (1.0f - std::exp(-1.5f * age)) / 1.5f);
    return Puff{alpha, radius, back, up, side};
}

} // namespace evg