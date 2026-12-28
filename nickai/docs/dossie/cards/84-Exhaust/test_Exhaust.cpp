#include "Exhaust.h"
#include "check.h"
using namespace evg;
int main() {
	Puff p;
	p = Exhaust(float(0.0599999987), float(0), float(0), float(0), 0u); NEAR(p.alpha, 0.04632031, 1e-3); NEAR(p.radius, 0.1158407, 1e-3); NEAR(p.back, 0.06824827, 2e-3); NEAR(p.up, 0.000576, 1e-3); NEAR(p.side, 0, 2e-3);
	p = Exhaust(float(0.5), float(0.400000006), float(0), float(1), 3u); NEAR(p.alpha, 0.102072, 1e-3); NEAR(p.radius, 0.2453463, 1e-3); NEAR(p.back, 0.6593671, 2e-3); NEAR(p.up, 0.07, 1e-3); NEAR(p.side, 0.1482444, 2e-3);
	p = Exhaust(float(1.20000005), float(1), float(3), float(-2), 5u); NEAR(p.alpha, 0.03918367, 1e-3); NEAR(p.radius, 0.3841206, 1e-3); NEAR(p.back, 1.572755, 2e-3); NEAR(p.up, 0.2544, 1e-3); NEAR(p.side, -1.287065, 2e-3);
	p = Exhaust(float(1.70000005), float(2), float(1), float(0.5), 11u); NEAR(p.alpha, 0.01031997, 1e-3); NEAR(p.radius, 0.4476831, 1e-3); NEAR(p.back, 1.694422, 2e-3); NEAR(p.up, 0.5644001, 1e-3); NEAR(p.side, 0.5426939, 2e-3);
	p = Exhaust(float(0.800000012), float(0.200000003), float(9.5), float(1), 2u); NEAR(p.alpha, 0, 1e-3); NEAR(p.radius, 0.2902667, 1e-3); NEAR(p.back, 0.6782865, 2e-3); NEAR(p.up, 0.1344, 1e-3); NEAR(p.side, 0.3341295, 2e-3);
	p = Exhaust(float(3), float(0.5), float(0), float(1), 1u); NEAR(p.alpha, 0, 1e-3); NEAR(p.radius, 0, 1e-3); NEAR(p.back, 0, 2e-3); NEAR(p.up, 0, 1e-3); NEAR(p.side, 0, 2e-3);
	p = Exhaust(float(-0.100000001), float(0.5), float(0), float(1), 1u); NEAR(p.alpha, 0, 1e-3); NEAR(p.radius, 0, 1e-3); NEAR(p.back, 0, 2e-3); NEAR(p.up, 0, 1e-3); NEAR(p.side, 0, 2e-3);
	for (unsigned s = 0; s < 40; ++s) { Puff b = Exhaust(0, .5f, 1, 1, s); for (int i = 1; i < 300; ++i) { Puff h = Exhaust(i * .01f, .5f, 1, 1, s); CHECK(h.alpha >= 0 && h.alpha < .33f && std::fabs(h.alpha - b.alpha) < .05f); if (h.alpha > 0 && b.alpha > 0) CHECK(h.radius >= b.radius && h.back >= b.back); b = h; } }
}
