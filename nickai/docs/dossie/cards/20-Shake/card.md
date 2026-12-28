# Shake.h: camera shake by impulse
```cpp
struct Shake { float trauma = 0; float time = 0; };
struct ShakeOut { float pitch, yaw, roll; };   // degrees
void Hit(Shake& s, float deltaV);              // m/s
ShakeOut Update(Shake& s, float dt);
```
1. Hit: trauma = min(1, trauma + deltaV / 14).
2. Update: time += dt. trauma = max(0, trauma - dt * 1.1). k = trauma * trauma.
3. Result: pitch = 3.0 * k * sin(time * 31), yaw = 2.2 * k * sin(time * 27 + 1.3), roll = 3.5 * k * sin(time * 23 + 2.1).
