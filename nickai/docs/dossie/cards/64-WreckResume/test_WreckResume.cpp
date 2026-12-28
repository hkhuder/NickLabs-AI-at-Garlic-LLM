#include "WreckResume.h"
#include "check.h"
using namespace evg;
int main() {
	NEAR(ShockTime(0, 1), 3, 1e-5); NEAR(ShockTime(4, 1), 7, 1e-5); NEAR(ShockTime(5, .5f), 6, 1e-5); NEAR(ShockTime(2, -1), 11, 1e-5); NEAR(ShockTime(2, 3), 5, 1e-5);
	Knocked g; g.age = 3.1f; g.ahead = 10; CHECK(MayResume(g)); auto no = [&](auto f) { Knocked k = g; f(k); CHECK(!MayResume(k)); }; auto yes = [&](auto f) { Knocked k = g; f(k); CHECK(MayResume(k)); };
	no([](Knocked& k) { k.age = 2.9f; }); no([](Knocked& k) { k.driver = false; }); no([](Knocked& k) { k.health = .45f; k.age = 100; }); yes([](Knocked& k) { k.health = .5f; k.age = 6.1f; }); no([](Knocked& k) { k.health = .5f; k.age = 5.9f; });
	no([](Knocked& k) { k.upZ = .9f; }); no([](Knocked& k) { k.speed = -.7f; }); yes([](Knocked& k) { k.speed = -.5f; }); no([](Knocked& k) { k.aside = -4.6f; }); yes([](Knocked& k) { k.aside = -4.4f; }); no([](Knocked& k) { k.turned = -66; }); yes([](Knocked& k) { k.turned = 64; });
	no([](Knocked& k) { k.ahead = 2.9f; }); yes([](Knocked& k) { k.scared = true; k.ahead = 1.6f; k.age = 1.3f; }); no([](Knocked& k) { k.scared = true; k.age = 1.1f; }); no([](Knocked& k) { k.scared = true; k.ahead = 1.4f; });
}
