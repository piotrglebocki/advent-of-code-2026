#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

// Seed: abcde
// Password start: 60
// Password length: 8

std::string find_password(std::string seed, long long start, int length) {
  const long long min_length = start + length;

  long long step = 1;
  long long str_size = seed.size();

  while (str_size < min_length) {
    std::cout << "str_size = " << str_size << "\n";
    auto tmp = seed.substr(step - 1, step);
    std::reverse(tmp.begin(), tmp.end());
    seed += tmp;
    str_size += tmp.size();
    ++step;
  }

  return seed.substr(start - 1, length);
}

long long part1(const std::vector<std::string>& lines) {
  (void)lines;
  // std::cout << find_password("abcde", 60, 8) << "\n"; // example
  std::cout << find_password("nrjgmfpv", 1492, 16) << "\n";
  return 0;
}

long long part2(const std::vector<std::string>& lines) {
  (void)lines;

  long long start = 100000000000000 + 1492;
  std::cout << find_password("abcde", start, 8) << "\n"; // example
  // std::cout << find_password("nrjgmfpv", start, 16) << "\n";
  std::cout << start << "\n";
  return 0;
}

}  // namespace

// Usage: dayNN [input file]   (default: input.txt, relative to the day directory)
int main(int argc, char* argv[]) {
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  const auto lines = read_string_lines(path);
  {
    std::cout << "====== Part 1 ======\n";
    ScopedTimeLog log("");
    const auto res = part1(lines);
    std::cout << "result   = " << res << '\n';
  }
  {
    std::cout << "\n====== Part 2 ======\n";
    ScopedTimeLog log("");
    const auto res = part2(lines);
    std::cout << "result   = " << res << '\n';
  }
  return 0;
}
