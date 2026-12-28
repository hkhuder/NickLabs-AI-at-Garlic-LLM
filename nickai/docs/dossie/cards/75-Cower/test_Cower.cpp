#include "Cower.h"
#include "check.h"
using namespace evg;
int main() {
	Cower a; CHECK(!CowerStep(a, .1f, 5, 3, false, .2f)); CHECK(CowerStep(a, .1f, 5, 3, true, .2f)); CHECK(a.done); NEAR(a.left, 2.1, 1e-4); NEAR(a.down, .5, 1e-4); CowerStep(a, .1f, 5, 3, true, .2f); NEAR(a.down, 1, 1e-4);
	int n = 0; while (CowerStep(a, .05f, 5, 3, true, .2f)) { CHECK(a.down <= 1 && a.down >= 0); CHECK(++n < 60); } CHECK(n > 35); CHECK(a.down < .2f); for (int i = 0; i < 20; ++i) CHECK(!CowerStep(a, .1f, 5, 3, true, .2f)); CHECK(a.down == 0);
	CHECK(!CowerStep(a, .1f, 5, 3, false, .2f)); CHECK(!a.done); CHECK(CowerStep(a, 9, 5, 3, true, .2f)); NEAR(a.left, 2.1, 1e-4); CHECK(!CowerStep(a, .1f, 5, 3, false, .2f)); CHECK(a.left == 0); NEAR(a.down, .22, 1e-3);
	Cower b; CHECK(!CowerStep(b, .1f, 5, 9.5f, true, .2f)); CHECK(b.done); CHECK(!CowerStep(b, .1f, 5, 2, true, .2f)); Cower c; CHECK(!CowerStep(c, .1f, 5, 3, true, .8f)); Cower d; CHECK(!CowerStep(d, .1f, 3, 3, true, .2f)); Cower e; CHECK(CowerStep(e, -1, 2, 3, true, .2f)); NEAR(e.left, 1.6, 1e-4);
}
