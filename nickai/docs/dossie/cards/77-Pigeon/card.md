# Pigeon.h: one pigeon on the sidewalk
```cpp
enum class PigeonDo { Stand, Peck, Walk, Fly };
struct Pigeon { float x = 0, y = 0, z = 0, yaw = 0, vx = 0, vy = 0, vz = 0, left = 0, air = 0; int count = 0; PigeonDo now = PigeonDo::Stand; };
void PigeonStep(Pigeon& s, float dt, unsigned seed, float dangerX, float dangerY, float dangerSpeed);
```
x, y, z: metres, z = 0 is the ground. yaw: degrees. dangerX, dangerY: position of the nearest person or car, dangerSpeed: its speed in m/s. left: seconds until the next decision. air: seconds in the air. Yaw 0 looks along +x, yaw 90 along +y.
1. When dt <= 0: return. When dt > 0.05: use dt = 0.05.
2. ax = x - dangerX, ay = y - dangerY, far = sqrt(ax*ax + ay*ay).
3. When now is not Fly and far < 1.6 + 0.5 * dangerSpeed: now = Fly, air = 0, own = (seed % 41) - 20 (as a signed int, degrees), yaw = atan2(ay, ax) * 180 / 3.14159265f + own (atan2 gives radians, so times 180 / pi), vx = 3.5 * cos(yaw), vy = 3.5 * sin(yaw), vz = 2.6.
4. This is a separate `if`, not an `else if`: in the same call in which the pigeon takes off it also runs. When now is Fly: air += dt. Speed up: vx += 2.5 * cos(yaw) * dt, vy += 2.5 * sin(yaw) * dt. When air > 1.5: vz -= 0.6 * dt, but never below 0.4. x += vx * dt, y += vy * dt, z += vz * dt. Return.
5. left -= dt. When left <= 0: count += 1, pick = (seed + count * 7) % 10. When pick < 5: now = Peck, left = 0.8 + (seed % 5) * 0.2. When pick is 5 or 6: now = Stand, left = 1.5. When pick > 6: now = Walk, left = 1.2, yaw += ((seed + count * 13) % 121) - 60 (signed int).
6. When now is Walk: x += 0.35 * cos(yaw) * dt, y += 0.35 * sin(yaw) * dt.
Convert degrees to radians with 3.14159265f / 180. Convert seed and the results of % to int before you subtract.
