#include "PrecisionAnalyzer.hpp"
#include <algorithm>
#include <cmath>

namespace precision {
Scan analyze(std::vector<Object> const& objects) {
    Scan s;
    std::vector<double> orbs;
    double lo = 0, hi = 0;
    bool hasBounds = false;
    for (auto const& o : objects) {
        if (!std::isfinite(o.x) || !std::isfinite(o.y)) continue;
        ++s.objects;
        // Decoration does not define playable length.
        if (o.kind != Kind::Other) {
            if (!hasBounds) { lo = hi = o.x; hasBounds = true; }
            lo = std::min(lo, o.x); hi = std::max(hi, o.x);
        }
        switch (o.kind) {
            case Kind::Hazard: ++s.hazards; break;
            case Kind::Orb: ++s.orbs; orbs.push_back(o.x); break;
            case Kind::Pad: ++s.pads; break;
            case Kind::Portal: ++s.portals; break;
            default: break;
        }
    }
    if (hasBounds) s.lengthBlocks = (hi - lo) / 30.;
    if (s.lengthBlocks > 0) {
        s.hazardDensity = 100. * s.hazards / s.lengthBlocks;
        s.orbDensity = 100. * s.orbs / s.lengthBlocks;
    }
    // Orbs at the same X may represent alternatives, not simultaneous inputs.
    std::sort(orbs.begin(), orbs.end());
    orbs.erase(std::unique(orbs.begin(), orbs.end()), orbs.end());
    if (orbs.size() >= 2) {
        std::vector<double> gaps;
        for (size_t i = 1; i < orbs.size(); ++i) gaps.push_back((orbs[i] - orbs[i-1]) / 30.);
        std::sort(gaps.begin(), gaps.end());
        s.hasOrbGap = true; s.minOrbGap = gaps.front();
        size_t n = gaps.size();
        s.medianOrbGap = n % 2 ? gaps[n/2] : (gaps[n/2-1] + gaps[n/2])/2.;
    }
    return s;
}
}
