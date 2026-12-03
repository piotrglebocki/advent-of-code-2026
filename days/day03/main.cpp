#include <iostream>
#include <string>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

constexpr char TREE = '#';
constexpr char GROUND = '.';

struct Square {
  int size;

  [[nodiscard]] bool fit_to_board(
      const std::vector<std::vector<char>>& grid, int top, int left
  ) const {
    const int grid_width = grid.front().size();
    const int grid_height = grid.size();
    return left + size <= grid_width && top + size <= grid_height;
  }

  [[nodiscard]] bool match(
      const std::vector<std::vector<char>>& grid, int top, int left
  ) const {
    return grid[top][left] == TREE && grid[top][left + size - 1] == TREE &&
           grid[top + size - 1][left] == TREE &&
           grid[top + size - 1][left + size - 1] == TREE;
  }
};

vector<Square> generate_all_possible_rect(int width, int height) {
  vector<Square> rectangles;
  int size = min(width, height);
  while (size > 1) {
    rectangles.emplace_back(size);
    --size;
  }
  return rectangles;
}

long long part1(const std::vector<std::vector<char>>& grid) {
  const int width = grid.front().size();
  const int height = grid.size();
  const auto& rectangles = generate_all_possible_rect(width, height);
  long long count = 0;

  for (const auto& rect : rectangles) {
    for (int left = 0; left < width; ++left) {
      for (int top = 0; top < height; ++top) {
        if (rect.fit_to_board(grid, top, left) && rect.match(grid, top, left)) {
          ++count;
        }
      }
    }
  }
  return count;
}

long long part2(const std::vector<std::vector<char>>& grid) {
  (void)grid;
  return 0;
}

}  // namespace

// Usage: dayNN [input file]   (default: input.txt, relative to the day directory)
int main(int argc, char* argv[]) {
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  const auto grid = read_char_lines(path);
  {
    std::cout << "====== Part 1 ======\n";
    ScopedTimeLog log("");
    std::cout << "result   = " << part1(grid) << '\n';
  }
  {
    std::cout << "\n====== Part 2 ======\n";
    ScopedTimeLog log("");
    std::cout << "result   = " << part2(grid) << '\n';
  }
  return 0;
}
