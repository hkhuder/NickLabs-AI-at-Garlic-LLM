#include "Pigeon.h"
#include "check.h"
using namespace evg;
int main() {
	Pigeon a; PigeonStep(a, 0, 0, 100, 0, 0); CHECK(a.count == 0); PigeonStep(a, .05f, 0, 100, 0, 0); CHECK(a.count == 1); CHECK(a.now == PigeonDo::Walk); NEAR(a.left, 1.2, 1e-4); NEAR(a.yaw, -47, 1e-3); NEAR(a.x, .35 * .05 * std::cos(-47 * 3.14159265 / 180), 1e-5); NEAR(a.y, .35 * .05 * std::sin(-47 * 3.14159265 / 180), 1e-5);
	Pigeon b; PigeonStep(b, .05f, 4, 100, 0, 0); CHECK(b.now == PigeonDo::Peck); NEAR(b.left, 1.6, 1e-4); CHECK(b.x == 0); Pigeon c; PigeonStep(c, .05f, 8, 100, 0, 0); CHECK(c.now == PigeonDo::Stand); NEAR(c.left, 1.5, 1e-4);
	Pigeon d; PigeonStep(d, .05f, 20, -3, 0, 1); CHECK(d.now != PigeonDo::Fly); PigeonStep(d, .05f, 20, -3, 0, 4); CHECK(d.now == PigeonDo::Fly); CHECK(std::fabs(d.yaw) < 1); CHECK(d.vx > 3.5f && d.vx < 3.8f); NEAR(d.vz, 2.6, 1e-4); NEAR(d.air, .05, 1e-5); CHECK(d.z > .12f && d.z < .14f);
	int n = d.count; for (int i = 0; i < 100; ++i) PigeonStep(d, .05f, 20, -3, 0, 4); CHECK(d.count == n); CHECK(d.z > 8 && d.x > 30); CHECK(d.vz >= .4f && d.vz < .7f); for (int i = 0; i < 40; ++i) PigeonStep(d, 1, 20, -3, 0, 4); NEAR(d.vz, .4, 1e-3);
	Pigeon e; PigeonStep(e, .05f, 0, 0, -1, 0); CHECK(e.now == PigeonDo::Fly); NEAR(e.yaw, 70, .01); Pigeon f; PigeonStep(f, .05f, 40, 0, -1, 0); NEAR(f.yaw, 110, .01);
}
