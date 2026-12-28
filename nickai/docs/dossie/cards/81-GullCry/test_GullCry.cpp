#include "GullCry.h"
#include "check.h"
using namespace evg;
int main() {
	CHECK(GullCry(0, 1).empty());
	for (unsigned seed = 0; seed < 12; ++seed) {
		auto s = GullCry(48000, seed); const int calls = 3 + int(seed % 3); CHECK(std::abs(int(s.size()) - int((calls * .42 + .1) * 48000)) <= 2); float p = 0; for (float v : s) { CHECK(std::isfinite(v)); p = std::fmax(p, std::fabs(v)); } NEAR(p, .8, 1e-3);
		auto E = [&](double a, double b) { double e = 0; int n = 0; for (int i = int(a * 48000); i < int(b * 48000) && i < int(s.size()); ++i) { e += s[i] * s[i]; ++n; } return n ? std::sqrt(e / n) : 0.; };
		for (int k = 0; k < calls; ++k) { CHECK(E(k * .42 + .06, k * .42 + .16) > .1); CHECK(E(k * .42 + .345, k * .42 + .415) < 1e-6); if (k) CHECK(E(k * .42 + .06, k * .42 + .16) < E((k - 1) * .42 + .06, (k - 1) * .42 + .16)); }
		int z = 0; for (int i = 4080; i < 4080 + 480; ++i) z += (s[i] < 0) != (s[i + 1] < 0); CHECK(z >= 22 && z <= 80); CHECK(s == GullCry(48000, seed));
	}
}
