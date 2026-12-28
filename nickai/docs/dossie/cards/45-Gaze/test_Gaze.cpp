#include "Gaze.h"
#include "check.h"
using namespace evg;
int main() {
	Gaze z = MakeGaze(5); Gaze y = z; float v = Next01(y); CHECK(v >= 0 && v < 1); CHECK(z.left >= 0 && z.left < 3); StepGaze(z, 0, 1); NEAR(z.yaw, 0, 1e-9);
	int window = 0, down = 0, ahead = 0; float worst = 0;
	for (unsigned s = 0; s < 60; ++s) { Gaze g = MakeGaze(s); float was = 0; for (int i = 0; i < 1800; ++i) { StepGaze(g, 1 / 30.f, -1); worst = std::fmax(worst, std::fabs(g.yaw - was)); was = g.yaw; CHECK(g.yaw < 7 && g.yaw > -66 && g.pitch > -33 && g.pitch < 3); if (i % 30 == 0) { if (g.goalYaw < -30) ++window; else if (g.goalPitch < -20) ++down; else ++ahead; } } }
	CHECK(worst < 9); CHECK(window > 700 && down > 500 && ahead > 1100);
	Gaze r = MakeGaze(9); r.left = 99; r.goalYaw = 40; for (int i = 0; i < 300; ++i) StepGaze(r, 1 / 60.f, 1); NEAR(r.yaw, 40, .01);
}
