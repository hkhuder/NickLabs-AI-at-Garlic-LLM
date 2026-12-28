#include "Siren.h"
#include "check.h"
#include <cmath>
#include <vector>
using namespace evg;
static float Hz(const std::vector<float>& v, int from, int n, float rate) { int c = 0; for (int i = from + 1; i < from + n; ++i) c += v[i - 1] < 0 && v[i] >= 0; return c * rate / n; }
int main() {
	CHECK(std::fabs(SirenPitch(SirenMode::Wail, 0.f) - 600.f) < 1.f); CHECK(std::fabs(SirenPitch(SirenMode::Wail, 2.5f) - 1350.f) < 1.f); CHECK(std::fabs(SirenPitch(SirenMode::Wail, 5.f) - 600.f) < 1.f);
	CHECK(std::fabs(SirenPitch(SirenMode::Yelp, .15f) - 1350.f) < 1.f); CHECK(std::fabs(SirenPitch(SirenMode::Yelp, .3f) - 600.f) < 1.f);
	SirenState s; std::vector<float> v; const float rate = 48000; float peak = 0, step = 0;
	for (int i = 0; i < 48000 * 5; ++i) { v.push_back(NextSample(s, SirenMode::Wail, rate)); peak = std::fmax(peak, std::fabs(v.back())); if (i) step = std::fmax(step, std::fabs(v[i] - v[i - 1])); }
	CHECK(peak <= 1.f && peak > .5f); CHECK(step < .35f);
	const float low = Hz(v, 0, 2400, rate), high = Hz(v, 48000 * 5 / 2 - 1200, 2400, rate); CHECK(low > 560 && low < 700); CHECK(high > 1270 && high < 1400);
	for (int i = 0; i < 100; ++i) { CHECK(std::isfinite(NextSample(s, SirenMode::Yelp, rate))); } CHECK(s.phase >= 0 && s.phase < 1);
}
