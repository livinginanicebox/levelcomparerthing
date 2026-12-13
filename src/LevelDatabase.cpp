#include "LevelDatabase.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace precision {
std::vector<Record> readDatabase(std::string const& text) {
    std::vector<Record> out;
    std::istringstream file(text); std::string line;
    if (!std::getline(file, line) || line != "precision-scans-v1") return out;
    while (std::getline(file, line) && out.size() < 10000) {
        std::istringstream in(line); Record r; int gap;
        if (in >> std::quoted(r.key) >> std::quoted(r.name) >> r.scan.objects >> r.scan.hazards >> r.scan.orbs >> r.scan.pads >> r.scan.portals >> r.scan.lengthBlocks >> r.scan.hazardDensity >> r.scan.orbDensity >> gap >> r.scan.minOrbGap >> r.scan.medianOrbGap &&
            r.scan.objects >= 0 && r.scan.hazards >= 0 && r.scan.orbs >= 0 && r.scan.pads >= 0 && r.scan.portals >= 0 && r.scan.lengthBlocks >= 0 && r.scan.hazardDensity >= 0 && r.scan.orbDensity >= 0 && r.scan.minOrbGap >= 0 && r.scan.medianOrbGap >= 0 && std::isfinite(r.scan.lengthBlocks) && std::isfinite(r.scan.hazardDensity) && std::isfinite(r.scan.orbDensity) && std::isfinite(r.scan.minOrbGap) && std::isfinite(r.scan.medianOrbGap)) {
            r.scan.hasOrbGap = gap != 0; out.push_back(r);
        }
    }
    return out;
}
std::string writeDatabase(std::vector<Record> const& records) {
    std::ostringstream out; out << "precision-scans-v1\n" << std::setprecision(17);
    for (auto const& r : records) {
        auto safe = [](std::string s) { std::replace(s.begin(), s.end(), '\n', ' '); std::replace(s.begin(), s.end(), '\r', ' '); return s; };
        auto const& s = r.scan;
        out << std::quoted(safe(r.key)) << ' ' << std::quoted(safe(r.name)) << ' ' << s.objects << ' ' << s.hazards << ' ' << s.orbs << ' ' << s.pads << ' ' << s.portals << ' ' << s.lengthBlocks << ' ' << s.hazardDensity << ' ' << s.orbDensity << ' ' << s.hasOrbGap << ' ' << s.minOrbGap << ' ' << s.medianOrbGap << '\n';
    }
    return out.str();
}
void upsert(std::vector<Record>& records, Record record) {
    for (auto& r : records) if (r.key == record.key) { r = std::move(record); return; }
    records.push_back(std::move(record));
}
std::vector<Match> findMatches(Scan const& s, std::string const& key, std::vector<Record> const& records, size_t limit) {
    std::vector<Match> out;
    auto delta = [](double a, double b) { return std::abs(std::log1p(a) - std::log1p(b)); };
    for (auto const& r : records) {
        if (r.key == key) continue;
        auto const& t = r.scan;
        double d = delta(s.lengthBlocks, t.lengthBlocks) + delta(s.hazardDensity, t.hazardDensity) + delta(s.orbDensity, t.orbDensity);
        if (s.hasOrbGap && t.hasOrbGap) d += delta(s.medianOrbGap, t.medianOrbGap);
        else if (s.hasOrbGap != t.hasOrbGap) d += 1.;
        out.push_back({r, d});
    }
    std::sort(out.begin(), out.end(), [](Match const& a, Match const& b) { return a.distance != b.distance ? a.distance < b.distance : a.record.name < b.record.name; });
    if (out.size() > limit) out.resize(limit);
    return out;
}
}
