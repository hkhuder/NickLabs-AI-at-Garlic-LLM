#include "BusWatch.h"
#include "check.h"
using namespace evg;
int main() {
	NEAR(BusWatch(0, 0), 0, 1e-9); NEAR(BusWatch(0, .2f), .5, 1e-3); NEAR(BusWatch(0, 1), 1, 1e-6); NEAR(BusWatch(0, 1.4f), .5, 1e-2); NEAR(BusWatch(0, 5), 0, 1e-9); NEAR(BusWatch(4, 67.2f), 1, 1e-6); NEAR(BusWatch(4, 70.8f), 0, 1e-9); NEAR(BusWatch(0, 71), 1, 1e-3); NEAR(BusWatch(0, 73), 0, 1e-9);
	int early = 0, late = 0; for (int i = 1; i < 6000; ++i) { float a = BusWatch(3, i * .01f), b = BusWatch(3, 60 + i * .01f); CHECK(a >= 0 && a <= 1.0001f); early += a > .5f; late += b > .5f; } CHECK(late > early);
}
