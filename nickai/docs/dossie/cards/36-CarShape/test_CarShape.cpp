#include "CarShape.h"
#include "check.h"
using namespace evg;
int main() {
	CarShape c;
	NEAR(Meet(c, {10, 0, .5f, -1, 0, 0}), 7.8, 1e-4);            // grille
	NEAR(Meet(c, {10, 0, 1.2f, -1, 0, 0}), 9.4, 1e-4);           // over the hood into the windscreen
	NEAR(Meet(c, {-10, 0, 1.2f, 1, 0, 0}), 8.7, 1e-4);           // rear window
	NEAR(Meet(c, {0, -5, 1.2f, 0, 1, 0}), 4.19, 1e-4);           // side window
	NEAR(Meet(c, {0, -5, .6f, 0, 1, 0}), 4.1, 1e-4);             // door
	NEAR(Meet(c, {1.7f, -5, 1.2f, 0, 1, 0}), -1, 1e-6);          // over the hood and away
	NEAR(Meet(c, {0, 0, 5, 0, 0, -1}), 3.55, 1e-4);              // roof from above
	NEAR(Meet(c, {2, 0, 5, 0, 0, -1}), 4.05, 1e-4);              // hood from above
	NEAR(Meet(c, {10, 0, .5f, 1, 0, 0}), -1, 1e-6);              // away from it
	NEAR(Meet(c, {0, -5, 1.6f, 0, 1, 0}), -1, 1e-6);             // above the roof
	NEAR(Meet(c, {0, 0, .5f, 1, 0, 0}), 0, 1e-6);                // begins inside
}
