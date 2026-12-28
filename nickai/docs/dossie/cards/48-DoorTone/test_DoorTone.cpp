#include "DoorTone.h"
#include "check.h"
using namespace evg;
int main() {
	NEAR(DoorToneSample(-1), 0, 1e-9); NEAR(DoorToneSample(.2f), 0, 1e-9); NEAR(DoorToneSample(.5f), 0, 1e-9); NEAR(DoorToneSample(.75f), 0, 1e-9);
	const double pi = 3.14159265358979, x = .08; NEAR(DoorToneSample(.08f), .35 * (std::sin(2 * pi * 1250 * x) + .25 * std::sin(4 * pi * 1250 * x)), 2e-3); NEAR(DoorToneSample(.28f + .0803f), .35 * (std::sin(2 * pi * 1250 * .0803) + .25 * std::sin(4 * pi * 1250 * .0803)), 4e-3);
	auto a = DoorTone(48000); CHECK(a.size() == 38400); float top[4] = {}; for (size_t i = 0; i < a.size(); ++i) { CHECK(std::isfinite(a[i])); size_t k = i / 9600; top[k > 3 ? 3 : k] = std::fmax(top[k > 3 ? 3 : k], std::fabs(a[i])); } CHECK(top[0] > .3f && top[1] > .3f && top[2] > .3f); CHECK(top[0] < .45f); CHECK(top[3] < 1e-6f || top[3] < .45f);
}
