#include "IdleHabit.h"
#include "check.h"
using namespace evg;
int main() {
	Habit a;
	a = IdleHabit(0.370000005f, 1u); CHECK(a.kind == 5); NEAR(a.weight, 0, 2e-3); NEAR(a.x, 0, 1e-3); NEAR(a.y, 0, 1e-4); NEAR(a.z, 0, 1e-3); NEAR(a.headPitch, 7.825181, .05); NEAR(a.headYaw, 27.38813, .05); CHECK(a.left == 0);
	a = IdleHabit(24.0500011f, 1u); CHECK(a.kind == 2); NEAR(a.weight, 0.7244372, 2e-3); NEAR(a.x, -0.005029611, 1e-3); NEAR(a.y, 0.06, 1e-4); NEAR(a.z, 1.719961, 1e-3); NEAR(a.headPitch, -5.795498, .05); NEAR(a.headYaw, 4.346623, .05); CHECK(a.left == 0);
	a = IdleHabit(83.9899979f, 1u); CHECK(a.kind == 3); NEAR(a.weight, 0.7407272, 2e-3); NEAR(a.x, 0.2, 1e-3); NEAR(a.y, -0.1, 1e-4); NEAR(a.z, 1.283334, 1e-3); NEAR(a.headPitch, -10.37018, .05); NEAR(a.headYaw, 0, .05); CHECK(a.left == 0);
	a = IdleHabit(96.2000046f, 1u); CHECK(a.kind == 4); NEAR(a.weight, 0.7010545, 2e-3); NEAR(a.x, 0.16, 1e-3); NEAR(a.y, -0.14, 1e-4); NEAR(a.z, 1.56, 1e-3); NEAR(a.headPitch, -6.746892, .05); NEAR(a.headYaw, 0, .05); CHECK(a.left == 0);
	a = IdleHabit(64.75f, 2u); CHECK(a.kind == 1); NEAR(a.weight, 0.6031888, 2e-3); NEAR(a.x, 0.3, 1e-3); NEAR(a.y, -0.02, 1e-4); NEAR(a.z, 1.22, 1e-3); NEAR(a.headPitch, -14.47653, .05); NEAR(a.headYaw, -6.031888, .05); CHECK(a.left == 1);
	int count[6] = {}, busy = 0, all = 0; for (unsigned s = 0; s < 80; ++s) { Habit b = IdleHabit(0, s); for (int i = 1; i < 3000; ++i) { Habit h = IdleHabit(i * .05f, s); CHECK(h.kind >= 0 && h.kind <= 5 && h.weight >= 0 && h.weight <= 1); if (h.kind == b.kind) CHECK(std::fabs(h.weight - b.weight) < .2f && std::fabs(h.headYaw - b.headYaw) < 8); ++count[h.kind]; busy += h.kind > 0; ++all; b = h; } }
	for (int k = 0; k < 6; ++k) CHECK(count[k] > 1000); CHECK(busy > all / 20 && busy < all / 5);
}
