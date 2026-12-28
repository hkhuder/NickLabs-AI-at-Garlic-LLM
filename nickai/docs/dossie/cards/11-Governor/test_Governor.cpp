#include "Governor.h"
#include "check.h"
using namespace evg;
int main() {
	Governor g; for (int i = 0; i < 19; ++i) Update(g, 40, .1f); NEAR(g.scale, 1, 1e-5); for (int i = 0; i < 3; ++i) Update(g, 40, .1f); NEAR(g.scale, .9, 1e-4);
	for (int i = 0; i < 1000; ++i) Update(g, 50, .1f); NEAR(g.scale, .4, 1e-4); for (int i = 0; i < 100; ++i) Update(g, 32, .1f); NEAR(g.scale, .4, 1e-4);
	for (int i = 0; i < 82; ++i) Update(g, 20, .1f); NEAR(g.scale, .45, 1e-3); for (int i = 0; i < 3000; ++i) Update(g, 20, .1f); NEAR(g.scale, 1, 1e-4);
	for (int i = 0; i < 200; ++i) Update(g, i % 10 ? 25 : 60, .1f); NEAR(g.scale, 1, 1e-4);   // single slow frames do not count
	CHECK(Scaled(60, .5f, 10) == 30); CHECK(Scaled(60, .4f, 30) == 30); CHECK(Scaled(5, .4f, 10) == 5); CHECK(Scaled(7, .5f, 0) == 4);
}
