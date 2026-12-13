#pragma once
#include "PrecisionAnalyzer.hpp"
#include <string>
#include <vector>

namespace precision {
struct Record { std::string key, name; Scan scan; };
struct Match { Record record; double distance; };
std::vector<Record> readDatabase(std::string const& text);
std::string writeDatabase(std::vector<Record> const& records);
std::vector<Match> findMatches(Scan const& scan, std::string const& key, std::vector<Record> const& records, size_t limit = 5);
void upsert(std::vector<Record>& records, Record record);
}
