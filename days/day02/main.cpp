#include <array>
#include <iostream>
#include <string>
#include <unordered_map>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

constexpr std::array<char, 6> pattern = {'r', 'o', 'y', 'g', 'b', 'v'};

long long part1(const std::string& program) {
  int position = 0;

  for (char c : program) {
    while (pattern.at((++position) % 6) != c);
  }
  return position;
}

long long part2(const std::string& program) {
  std::unordered_map<char, int> char_counts;
  for (char c : program) {
    ++char_counts[c];
  }

  int size = static_cast<int>(program.size());
  int distance = 0;
  int position = 0;

  while (size-- > 0) {
    char current = pattern.at(position % 6);
    for (int i = 6; i >= 1; --i) {
      const int new_position = (position + i) % 6;
      const char new_char = pattern.at(new_position);
      const int count = char_counts[new_char];
      if (count > 0) {
        --char_counts[new_char];
        position = new_position;
        distance += i;
        break;
      }
    }
  }
  return distance;
}

}  // namespace

// Usage: dayNN [input file]   (default: input.txt, relative to the day directory)
int main(int argc, char* argv[]) {
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  const auto lines = read_string_lines(path);

  std::cout << "Part 1: " << part1(lines[0]) << '\n';
  std::cout << "Part 2: " << part2(lines[0]) << '\n';
  return 0;
}
