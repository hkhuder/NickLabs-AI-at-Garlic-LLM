#include "Shake.h"
#include "check.h"
#include <cmath>
using namespace evg;
int main() {
	Shake s; ShakeOut o = Update(s, .1f); NEAR(o.pitch, 0, 1e-6); NEAR(o.yaw, 0, 1e-6); NEAR(o.roll, 0, 1e-6);
	Hit(s, 7); NEAR(s.trauma, .5, 1e-5); Hit(s, 70); NEAR(s.trauma, 1, 1e-6);
	o = Update(s, .1f); NEAR(s.trauma, .89, 1e-5); NEAR(s.time, .2, 1e-5);
	double k = .89 * .89; NEAR(o.pitch, 3 * k * std::sin(6.2), 1e-3); NEAR(o.yaw, 2.2 * k * std::sin(6.7), 1e-3); NEAR(o.roll, 3.5 * k * std::sin(6.7), 1e-3);
	for (int i = 0; i < 20; ++i) o = Update(s, .1f);
	NEAR(s.trauma, 0, 1e-6); NEAR(o.roll, 0, 1e-6);
}
