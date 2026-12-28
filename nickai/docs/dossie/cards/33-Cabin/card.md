# Cabin.h: a bullet flies on through a window or a door and may hit somebody inside
```cpp
struct Point3 { float x = 0, y = 0, z = 0; };
struct CabinHit { int seat = -1; bool head = false; float along = 0; float damage = 0; };
CabinHit Through(const Point3& p, const Point3& d, const Point3* hips, int count, float belt, float damage);
```
Car coordinates in m: x forward, y right, z up. p: where the bullet enters the car, d: its direction, length 1. hips: seat positions of the people inside. belt: height above which there is glass.
left = damage * (p.z > belt ? 0.85 : 0.35).
For each seat i look at 13 points s_k = hips[i] + (0, 0, 0.06*k), k = 0..12. For each: u = (s_k - p) dot d; skip the point if u < 0; dist = length of (p + d*u - s_k). Take the k with the smallest dist (the first one if equal). The seat is hit if dist < (k >= 9 ? 0.13 : 0.22). Of all seats hit, take the one with the smallest u at its chosen point.
Result: seat = its index, head = k >= 9, along = u, damage = left * (head ? 3 : 1). Nobody hit: seat -1, head false, along 0, damage 0.
