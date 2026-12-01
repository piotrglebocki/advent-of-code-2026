#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "utils/input_utils.h"

namespace {

std::vector<std::pair<int, int>> collect_entries(const std::vector<std::string>& lines) {
  std::unordered_map<int, int> items_count;
  for (const auto& line : lines) {
    int num = stoi(line);
    ++items_count[num];
  }
  std::vector<std::pair<int, int>> entries;
  entries.reserve(items_count.size());

  for (const auto& [num, count] : items_count) {
    entries.emplace_back(num, count);
  }
  return entries;
}

long long part1(const std::vector<std::string>& lines) {
  auto entries = collect_entries(lines);
  std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
  long long res = 1;
  for (size_t i = 0; i < 3; ++i) res *= entries[i].first;
  return res;
}

long long part2(const std::vector<std::string>& lines) {
  auto entries = collect_entries(lines);
  std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
  long long res = 1;
  for (size_t i = 0; i < 3; ++i) res *= entries[i].first;
  return res;
}

}  // namespace

// Usage: dayNN [input file]   (default: input.txt, relative to the day directory)
int main(int argc, char* argv[]) {
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  const auto lines = read_string_lines(path);

  std::cout << "Part 1: " << part1(lines) << '\n';
  std::cout << "Part 2: " << part2(lines) << '\n';
  return 0;
}
