#include <cmath>

namespace evg {

struct Knocked {
    float age = 0, speed = 0, health = 1, upZ = 1, aside = 0, turned = 0, ahead = 0;
    bool driver = true, scared = false;
    unsigned seed = 0;
};

inline float ShockTime(unsigned seed, float health) {
    float h = health;
    if (h < 0.0f) h = 0.0f;
    if (h > 1.0f) h = 1.0f;
    return 3.0f + static_cast<float>(seed % 5) + 6.0f * (1.0f - h);
}

inline bool MayResume(const Knocked& k) {
    float need = ShockTime(k.seed, k.health);
    if (k.scared) {
        need = 0.4f * need;
    }
    float room = k.scared ? 1.5f : 3.0f;
    return (k.driver && k.health > 0.45f && k.upZ > 0.94f && std::fabs(k.speed) < 0.6f && std::fabs(k.aside) < 4.5f && std::fabs(k.turned) < 65.0f && k.ahead > room && k.age >= need);
}

} // namespace evg