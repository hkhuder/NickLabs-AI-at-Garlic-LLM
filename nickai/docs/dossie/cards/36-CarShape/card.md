# CarShape.h: where a bullet meets a car (hood, slanted windows, roof, trunk)
```cpp
struct Ray3 { float px = 0, py = 0, pz = 0, dx = 1, dy = 0, dz = 0; };
struct CarShape { float back = -2.2f, front = 2.2f, half = 0.9f, floor = 0.15f, belt = 0.95f, roof = 1.45f; float cabinBack = -1.6f, cabinFront = 0.9f, slope = 0.6f; };
float Meet(const CarShape& c, const Ray3& r);
```
m; x forward, y right, z up. Meet returns the distance along the ray (d has length 1) to the first contact, or -1 if the ray passes the car. The car is the union of two convex bodies, each given by planes: a point is inside a body if a*x + b*y + c*z <= e for all of its planes.
Lower body, 6 planes: x <= front; -x <= -back; y <= half; -y <= half; z <= belt; -z <= -floor.
Cabin, 6 planes: y <= 0.9*half; -y <= 0.9*half; z <= roof; -z <= -belt; x + k*z <= cabinFront + k*belt; -x + k*z <= -cabinBack + k*belt; with k = slope/(roof-belt).
Ray against one convex body: enter = 0, leave = 1e9. For each plane (a,b,c,e): n = a*dx + b*dy + c*dz, s = e - (a*px + b*py + c*pz). If |n| < 1e-7: if s < 0 the body is missed. Else t = s/n; if n < 0: enter = max(enter, t), else leave = min(leave, t). The body is met if enter <= leave, at distance enter.
Result: the smaller of the distances of the bodies that are met, or -1 if none is.
