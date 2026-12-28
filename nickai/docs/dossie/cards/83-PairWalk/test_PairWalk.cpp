#include "PairWalk.h"
#include "check.h"
using namespace evg;
int main() {
	PairSpot p;
	p = PairWalk(float(3), float(1.29999995), float(2.5), float(0), 1u); NEAR(p.side, 0.64, 1e-3); NEAR(p.back, -0.04189685, 2e-3); NEAR(p.speed, 1.333517, 2e-3); NEAR(p.headYaw, -34.23864, .05); CHECK(p.talking == 1);
	p = PairWalk(float(8.5), float(1.39999998), float(1.39999998), float(0.5), 4u); NEAR(p.side, -0.3499999, 1e-3); NEAR(p.back, 0.4855474, 2e-3); NEAR(p.speed, 1.411562, 2e-3); NEAR(p.headYaw, 0, .05); CHECK(p.talking == 0);
	p = PairWalk(float(20), float(1.20000005), float(0.899999976), float(2.5), 7u); NEAR(p.side, 0, 1e-3); NEAR(p.back, 1.085616, 2e-3); NEAR(p.speed, 1.9, 2e-3); NEAR(p.headYaw, 0, .05); CHECK(p.talking == 0);
	p = PairWalk(float(41), float(1.5), float(3), float(-1), 12u); NEAR(p.side, -0.68, 1e-3); NEAR(p.back, -0.07954395, 2e-3); NEAR(p.speed, 1, 2e-3); NEAR(p.headYaw, 0, .05); CHECK(p.talking == 0);
	p = PairWalk(float(5), float(0.200000003), float(2), float(-2), 30u); NEAR(p.side, -0.68, 1e-3); NEAR(p.back, 0.06445278, 2e-3); NEAR(p.speed, 0, 2e-3); NEAR(p.headYaw, 0, .05); CHECK(p.talking == 0);
	p = PairWalk(float(66.5999985), float(1.35000002), float(1.54999995), float(0.100000001), 95u); NEAR(p.side, 0.6075, 1e-3); NEAR(p.back, 0.236863, 2e-3); NEAR(p.speed, 1.24051, 2e-3); NEAR(p.headYaw, 0, .05); CHECK(p.talking == 0);
	int talk = 0, all = 0; for (unsigned s = 0; s < 60; ++s) for (int i = 0; i < 1200; ++i) { PairSpot h = PairWalk(i * .05f, 1.3f, 2.5f, .1f, s); CHECK(std::fabs(h.side) > .6f && std::fabs(h.side) < .8f && h.speed > .7f && h.speed < 2.1f && std::fabs(h.headYaw) < 39); if (h.headYaw != 0) CHECK((h.headYaw < 0) == (h.side > 0)); talk += h.talking; ++all; } CHECK(talk > all / 2 && talk < all * 7 / 10);
}
