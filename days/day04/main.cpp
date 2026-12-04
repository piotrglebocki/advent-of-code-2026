#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

bool period_ok(std::string_view barcode, size_t period) {
  for (size_t r = 0; r < period; ++r) {
    char seen = '?';
    for (size_t i = r; i < barcode.size(); i += period) {
      if (barcode[i] == '?') {
        continue;
      }
      if (seen == '?') {
        seen = barcode[i];
      } else if (seen != barcode[i]) {
        return false;
      }
    }
  }
  return true;
}

long long min_instructions(const std::string& barcode) {
  size_t count = 1;
  while (count < barcode.size()) {
    if (period_ok(barcode, count)) {
      return count;
    }
    ++count;
  }
  return count;
}

long long part1(const std::vector<std::string>& lines) {
  long long sum = 0;
  for (const auto& line : lines) {
    sum += min_instructions(line);
  }
  return sum;
}

long long part2(const std::vector<std::string>& lines) {
  std::string barcode = "";
  for (const auto& line : lines) {
    barcode += line;
  }
  return min_instructions(barcode);
}

}  // namespace

// Usage: dayNN [input file]   (default: input.txt, relative to the day directory)
int main(int argc, char* argv[]) {
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  const auto lines = read_string_lines(path);
  {
    std::cout << "====== Part 1 ======\n";
    ScopedTimeLog log("");
    std::cout << "result   = " << part1(lines) << '\n';
  }
  {
    std::cout << "\n====== Part 2 ======\n";
    ScopedTimeLog log("");
    std::cout << "result   = " << part2(lines) << '\n';
  }
  return 0;
}
