#include "SunBreak.h"
#include "check.h"
using namespace evg;
int main() {
	SunState s; s.rng = 77; SunState w = s; SunBreak(s, 0, 0); CHECK(s.rng == w.rng && s.left == w.left && s.sun == 0); SunBreak(s, -1, 0); CHECK(s.rng == w.rng && s.left == w.left);
	SunBreak(s, .1f, 0); unsigned r = 77; auto u = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return float(r >> 8) / 16777216.0f; }; NEAR(s.goal, .45f + .55f * u(), 1e-5); NEAR(s.left, 35 + 60 * u(), 1e-4); NEAR(s.sun, .1 / 9, 1e-5); CHECK(s.rng == r);
	double open = 0, t = 0; int breaks = 0; float was = s.sun, g = s.goal; for (int i = 0; i < 400000; ++i) { SunBreak(s, .1f, 0); CHECK(s.sun >= 0 && s.sun <= 1); CHECK(std::fabs(s.sun - was) <= .1f / 9 + 1e-5f); if (s.goal > 0 && g == 0) { ++breaks; CHECK(s.goal >= .45f); } was = s.sun; g = s.goal; open += s.sun > .3f; ++t; }
	CHECK(breaks > 250 && breaks < 420); NEAR(open / t, .55, .12);
	for (int i = 0; i < 80; ++i) SunBreak(s, .1f, .5f); CHECK(s.sun == 0 && s.goal == 0); NEAR(s.left, 20, 1e-4); unsigned k = s.rng; SunBreak(s, .1f, .5f); CHECK(s.rng == k); for (int i = 0; i < 190; ++i) SunBreak(s, .1f, 0); CHECK(s.sun == 0);
	SunState z; z.rng = 0; for (int i = 0; i < 100; ++i) SunBreak(z, .1f, 0); CHECK(z.goal > 0); z.sun = .5f; z.goal = .5f; z.left = 50; SunBreak(z, 1, 0); CHECK(z.sun == .5f);
}
