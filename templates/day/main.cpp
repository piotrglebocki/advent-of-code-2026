#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::vector<std::string> readLines(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw std::runtime_error("Cannot open input file: " + path);
  }
  std::vector<std::string> lines;
  for (std::string line; std::getline(in, line);) {
    lines.push_back(line);
  }
  return lines;
}

long long part1(const std::vector<std::string>& lines) {
  (void)lines;
  return 0;
}

long long part2(const std::vector<std::string>& lines) {
  (void)lines;
  return 0;
}

}  // namespace

// Usage: dayNN [input file]   (default: input.txt, relative to the day directory)
int main(int argc, char* argv[]) {
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  const auto lines = readLines(path);

  std::cout << "Part 1: " << part1(lines) << '\n';
  std::cout << "Part 2: " << part2(lines) << '\n';
  return 0;
}
