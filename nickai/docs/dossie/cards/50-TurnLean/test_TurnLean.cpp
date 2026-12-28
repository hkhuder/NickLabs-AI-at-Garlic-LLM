#include "TurnLean.h"
#include "check.h"
using namespace evg;
int main() {
	TurnLean a; NEAR(StepLean(a, .1f, 170, 5), 0, 1e-6); CHECK(a.known); NEAR(StepLean(a, 0, 175, 5), 0, 1e-6);
	TurnLean b; float y = 170; for (int i = 0; i < 180; ++i) { StepLean(b, 1 / 60.f, y, 2); y += 1; if (y > 180) y -= 360; } NEAR(b.roll, .8 * std::atan(2 * 60 * 3.14159265 / 180 / 9.81) * 57.29578, .1); CHECK(b.roll > 0);
	for (int i = 0; i < 120; ++i) StepLean(b, 1 / 60.f, y, 4); NEAR(b.roll, 0, .05);
	TurnLean c; for (int i = 0; i < 180; ++i) StepLean(c, 1 / 60.f, -5.f * i, 9); NEAR(c.roll, -14, .05);
	TurnLean d; for (int i = 0; i < 60; ++i) StepLean(d, 1 / 60.f, 3.f * i, 0); NEAR(d.roll, 0, 1e-6);
}
