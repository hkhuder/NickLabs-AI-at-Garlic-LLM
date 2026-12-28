# Exhaust.h: one puff of exhaust on a cool day
```cpp
struct Puff { float alpha = 0, radius = 0, back = 0, up = 0, side = 0; };
Puff Exhaust(float age, float throttle, float carSpeed, float windSide, unsigned seed);
```
Write the struct exactly as above into the header first, then the function, both inside namespace evg.
age: seconds since the puff left the pipe. throttle: 0 to 1. carSpeed: m/s. windSide: wind across, m/s. radius, back, up, side: metres from the pipe. The same input always gives the same result.
1. life = 1.6 + 0.1 * (seed % 6). When age < 0 or age >= life: return a Puff with all default values.
2. u = age / life. th = throttle clamped to 0..1.
3. thin = 1 - carSpeed / 9, clamped to 0..1. in = age / 0.12, at most 1.
4. alpha = (0.10 + 0.22 * th) * thin * in * (1 - u) * (1 - u).
5. radius = 0.05 + 0.34 * sqrt(u) * (1 + 0.3 * th).
6. v0 = 1.2 + 2.0 * th. back = v0 / 1.8 * (1 - exp(-1.8 * age)).
7. up = 0.16 * age * age + 0.02 * (seed % 4) * age.
8. side = windSide * (age - (1 - exp(-1.5 * age)) / 1.5).
