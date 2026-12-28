# PairWalk.h: where the second person of a pair walks, next to the first
```cpp
struct PairSpot { float side = 0, back = 0, speed = 0, headYaw = 0; bool talking = false; };
PairSpot PairWalk(float clock, float walkSpeed, float freeWidth, float gapBehind, unsigned seed);
```
clock: seconds. walkSpeed: speed of the first person, m/s. freeWidth: free width of the sidewalk in metres. gapBehind: how far the second person is behind the first at this moment, metres. side: wanted place to the side in metres, right is positive. back: wanted place behind the first person in metres. speed: m/s for the second person. headYaw: degrees, right is positive. The same input always gives the same result. pi = 3.14159265f as a local constant inside the function.
1. sgn = 1 when seed is odd, else -1. want = 0.62 + 0.02 * (seed % 9).
2. t = (freeWidth - 1.1) / 0.6, clamped to 0..1. w = t * t * (3 - 2 * t). (w is 1 on a wide sidewalk, 0 on a narrow one.)
3. side = sgn * want * w. back = 1.1 * (1 - w) + 0.08 * sin(2 * pi * clock / 7 + (seed % 13)).
4. c = (gapBehind - back) * 0.8, clamped to -0.5..0.7. speed = walkSpeed + c, but never below 0.
5. period = 14 + (seed % 7). x = clock + (seed % 31) * 0.7. local = x - floor(x / period) * period.
6. talking = (w > 0.5) and (local < period * 0.6).
7. When talking: u = local / (period * 0.6), s = sin(pi * u), headYaw = -sgn * 38 * s * s * (0.6 + 0.4 * sin(2 * pi * local / 3.1)). When not talking: headYaw = 0.
