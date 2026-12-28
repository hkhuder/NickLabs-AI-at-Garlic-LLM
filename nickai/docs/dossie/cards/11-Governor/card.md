# Governor.h: keeps the frame rate by asking for fewer cars and people
```cpp
struct Governor { float scale = 1; float slow = 0; float calm = 0; };
float Update(Governor& g, float frameMs, float dt);   // returns g.scale
int Scaled(int wanted, float scale, int least);
```
Update: the goal is 33.3 ms.
- If frameMs > 34.5: slow += dt and calm = 0. If frameMs < 29: calm += dt and slow = 0. Otherwise slow = 0 and calm = 0.
- If slow >= 2: scale -= 0.1 and slow = 0.
- If calm >= 8: scale += 0.05 and calm = 0.
- Limit scale to 0.4..1. Return scale.
Scaled: wanted * scale rounded to the nearest integer (std::lround), but at least `least`, and never more than wanted.
