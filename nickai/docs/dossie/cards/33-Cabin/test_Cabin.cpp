#include "Cabin.h"
#include "check.h"
using namespace evg;
int main() {
	Point3 seats[2] = {{0, -.4f, .5f}, {-.9f, .4f, .5f}};
	CabinHit a = Through({1.2f, -.4f, 1.16f}, {-1, 0, 0}, seats, 2, .95f, 40); CHECK(a.seat == 0 && a.head); NEAR(a.along, 1.2, 1e-4); NEAR(a.damage, 102, 1e-2);
	CabinHit b = Through({0, -.95f, .8f}, {0, 1, 0}, seats, 2, .95f, 40); CHECK(b.seat == 0 && !b.head); NEAR(b.damage, 14, 1e-3); NEAR(b.along, .55, 1e-4);
	CabinHit c = Through({1.2f, .1f, 1.1f}, {-1, 0, 0}, seats, 2, .95f, 40); CHECK(c.seat == -1); NEAR(c.damage, 0, 1e-6); CHECK(Through({1.2f, -.4f, 1.0f}, {1, 0, 0}, seats, 2, .95f, 40).seat == -1);
	CabinHit d = Through({1.2f, .4f, .9f}, {-1, 0, 0}, seats, 2, .95f, 40); CHECK(d.seat == 1 && !d.head); CHECK(Through({1.2f, 0, .8f}, {-1, 0, 0}, seats, 0, .95f, 40).seat == -1); Point3 row[2] = {{-.9f, 0, .5f}, {0, 0, .5f}}; CHECK(Through({1.2f, 0, .8f}, {-1, 0, 0}, row, 2, .5f, 40).seat == 1);
}
