# WreckResume.h: may the driver of a car that was hit drive on?
```cpp
struct Knocked { float age = 0, speed = 0, health = 1, upZ = 1, aside = 0, turned = 0, ahead = 0; bool driver = true, scared = false; unsigned seed = 0; };
float ShockTime(unsigned seed, float health);
bool MayResume(const Knocked& k);
```
age: seconds since the crash. speed: m/s. health: 1 undamaged, 0 destroyed. upZ: 1 upright, 0 on its side. aside: metres to the middle of the lane, may be negative. turned: degrees between car and lane, may be negative. ahead: free metres in front.
ShockTime: 3 + float(seed % 5) + 6 * (1 - h) seconds, h = health limited to 0 to 1.
MayResume, in this order:
1. need = ShockTime(seed, health); when scared: need = 0.4 * need.
2. room = scared ? 1.5 : 3.
3. Return true only when all of these hold: driver; health > 0.45; upZ > 0.94; |speed| < 0.6; |aside| < 4.5; |turned| < 65; ahead > room; age >= need. Otherwise false.
