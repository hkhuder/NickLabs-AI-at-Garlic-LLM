#include "WingClap.h"
#include "check.h"
using namespace evg;
int main() {
	CHECK(WingClap(0, 1).empty()); CHECK(WingClap(-5, 1).empty());
	auto E = [](const std::vector<float>& s, float a, float b) { double e = 0; int n = 0; for (int i = int(a * 48000); i < int(b * 48000) && i < int(s.size()); ++i) { e += s[i] * s[i]; ++n; } return std::sqrt(e / n); };
	for (unsigned seed : { 0u, 1u, 7u, 99u }) {
		auto s = WingClap(48000, seed); CHECK(std::abs(int(s.size()) - 52800) <= 1); float p = 0; for (float v : s) { CHECK(std::isfinite(v)); p = std::fmax(p, std::fabs(v)); } NEAR(p, .9, 1e-3);
		for (int k = 0; k < 9; ++k) CHECK(E(s, .115f * k + .002f, .115f * k + .02f) > 3 * E(s, .115f * k + .07f, .115f * k + .089f));
		for (int k = 0; k < 9; ++k) CHECK(E(s, .115f * k + .0915f, .115f * k + .1145f) < 1e-6);
		CHECK(E(s, 0, .09f) > 1.6 * E(s, .92f, 1.01f)); CHECK(E(s, 1.02f, 1.09f) < 1e-6); CHECK(s == WingClap(48000, seed));
	}
	CHECK(WingClap(48000, 1) != WingClap(48000, 2));
}
