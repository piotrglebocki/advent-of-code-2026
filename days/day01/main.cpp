#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "utils/input_utils.h"

namespace {

using Entry = std::pair<int, int>;

bool compare_by_occurences(const Entry& a, const Entry& b) {
  return a.second > b.second;
}

std::vector<Entry> collect_entries(const std::vector<std::string>& lines) {
  std::unordered_map<int, int> items_count;
  for (const auto& line : lines) {
    int num = stoi(line);
    ++items_count[num];
  }
  std::vector<Entry> entries;
  entries.reserve(items_count.size());

  for (const auto& [num, count] : items_count) {
    entries.emplace_back(num, count);
  }
  std::sort(entries.begin(), entries.end(), compare_by_occurences);
  return entries;
}

long long multiply(const std::vector<Entry>& entries, size_t from, size_t to) {
  long long res = 1;
  for (size_t i = from; i < to; ++i) {
    res *= entries[i].first;
  }
  return res;
}

long long part1(const std::vector<std::string>& lines) {
  const auto entries = collect_entries(lines);
  return multiply(entries, 0, 3);
}

long long part2(const std::vector<std::string>& lines) {
  const auto entries = collect_entries(lines);
  return multiply(entries, entries.size() - 3, entries.size());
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
