#include <array>
#include <iostream>
#include <string>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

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

struct Point {
  int row;
  int col;
};

struct RotatedSquare {
  RotatedSquare(int row, int col, int size) {
    points[0] = Point{.row = row, .col = col};
    points[1] = Point{.row = row, .col = col + size - 1};
    points[2] = Point{.row = row + size - 1, .col = col + size - 1};
    points[3] = Point{.row = row + size - 1, .col = col};
  }

  [[nodiscard]] bool match(const std::vector<std::vector<char>>& grid) const {
    for (const auto& [row, col] : points) {
      if (grid[row][col] == GROUND) return false;
    }
    return true;
  }

  void rotate() {
    ++points[0].col;
    ++points[1].row;
    --points[2].col;
    --points[3].row;
  }

 private:
  std::array<Point, 4> points;
};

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
  const int width = grid.front().size();
  const int height = grid.size();
  const auto& rectangles = generate_all_possible_rect(width, height);
  long long count = 0;

  for (const auto& rect : rectangles) {
    for (int left = 0; left < width; ++left) {
      for (int top = 0; top < height; ++top) {
        if (rect.fit_to_board(grid, top, left)) {
          RotatedSquare rot_rect(left, top, rect.size);
          for (int i = 0; i < rect.size - 1; ++i) {
            if (rot_rect.match(grid)) {
              ++count;
            }
            rot_rect.rotate();
          }
        }
      }
    }
  }
  return count;
}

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