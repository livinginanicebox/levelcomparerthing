#pragma once
#include <vector>

namespace precision {
enum class Kind { Other, Hazard, Orb, Pad, Portal, Solid };
struct Object { double x, y; Kind kind; };
struct Scan {
    int objects = 0, hazards = 0, orbs = 0, pads = 0, portals = 0;
    double lengthBlocks = 0, hazardDensity = 0, orbDensity = 0;
    double medianOrbGap = 0, minOrbGap = 0;
    bool hasOrbGap = false;
};
// Descriptive geometry only: no inferred input windows or difficulty ratings.
Scan analyze(std::vector<Object> const& objects);
}
