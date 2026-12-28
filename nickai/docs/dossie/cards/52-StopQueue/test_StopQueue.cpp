#include "StopQueue.h"
#include "check.h"
using namespace evg;
int main() {
	for (unsigned s = 0; s < 50; ++s) for (int p = 0; p < 14; ++p) { Spot q = WaitSpot(p, s); const float m = .9f + .95f * (p / 2) + .45f * (p % 2); CHECK(std::fabs(q.along - m) <= .1501f); const float k = .9f + .85f * (p % 2); CHECK(q.back >= k - 1e-4f && q.back <= k + .2501f); if (p && s % 3 == 0) NEAR(q.turn, p % 2 ? 0 : 180, 1e-4); else CHECK(std::fabs(q.turn) <= 35.01f); }
	float least = 99; for (int i = 0; i < 12; ++i) for (int j = i + 1; j < 12; ++j) { Spot a = WaitSpot(i, i * 5 + 1), b = WaitSpot(j, j * 5 + 1); least = std::fmin(least, std::hypot(a.along - b.along, a.back - b.back)); } CHECK(least > .5f);
	unsigned h = 4 * 2654435761u + 77u; h ^= h << 13; h ^= h >> 17; h ^= h << 5; NEAR(WaitSpot(0, 4).along, .9 + .3 * (float(h >> 8) / 16777216.f - .5), 1e-4);
}
