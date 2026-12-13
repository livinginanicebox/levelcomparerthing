#include "../src/PrecisionAnalyzer.hpp"
#include "../src/LevelDatabase.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <iostream>
using namespace precision;
int main() {
    auto empty = analyze({});
    assert(empty.objects == 0 && !empty.hasOrbGap);
    auto s = analyze({{0, 0, Kind::Orb}, {30, 0, Kind::Orb}, {30, 10, Kind::Orb}, {90, 0, Kind::Hazard}, {30000, 0, Kind::Other}, {std::numeric_limits<double>::quiet_NaN(), 0, Kind::Orb}});
    assert(s.objects == 5 && s.orbs == 3 && s.hazards == 1);
    assert(s.lengthBlocks == 3 && s.hasOrbGap && s.minOrbGap == 1 && s.medianOrbGap == 1);
    assert(std::abs(s.orbDensity - 100) < 1e-9);
    auto noGap = analyze({{1, 1, Kind::Pad}, {1, 5, Kind::Pad}});
    assert(!noGap.hasOrbGap && noGap.lengthBlocks == 0 && noGap.orbDensity == 0);
    std::vector<Record> db;
    upsert(db, {"a", "One \"quoted\" level", s}); upsert(db, {"b", "Two", noGap});
    upsert(db, {"a", "Updated", s}); assert(db.size() == 2);
    auto copy = readDatabase(writeDatabase(db));
    assert(copy.size() == 2 && copy[0].name == "Updated");
    auto matches = findMatches(s, "b", copy);
    assert(matches.size() == 1 && matches[0].record.key == "a" && matches[0].distance == 0);
    assert(findMatches(s, "b", copy, 0).empty());
    assert(readDatabase("unknown\n").empty());
    assert(readDatabase("precision-scans-v1\ninvalid\n").empty());
    std::cout << "core tests passed\n";
}
