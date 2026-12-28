#pragma once
#include <cstdio>
#include <cstdlib>
#include <cmath>
#define CHECK(c) do { if (!(c)) { std::printf("line %d: CHECK(%s) is false\n", __LINE__, #c); std::exit(1); } } while (0)
#define NEAR(a, b, t) do { double _a = (a), _b = (b); if (!(std::fabs(_a - _b) <= (t))) { std::printf("line %d: %s = %g, expected %g\n", __LINE__, #a, _a, _b); std::exit(1); } } while (0)
