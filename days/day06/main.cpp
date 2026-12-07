#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

struct Connection {
  int from = INT_MIN;
  std::vector<int> to;

  void print() const {
    std::cout << from << "->";
    for (auto it : to) {
      std::cout << it << ",";
    }
    std::cout << "\n";
  }
};

Connection parse_line(const std::string& line) {
  Connection connection{};
  std::string digits{};
  for (size_t i = 0; i < line.size(); ++i) {
    const char c = line[i];
    bool is_digit = isdigit(c) != 0;
    if (is_digit) {
      digits += c;
    }
    if (!is_digit || i == line.size() - 1) {
      if (!digits.empty()) {
        int to = stoi(digits);
        digits = "";
        if (connection.from == INT_MIN) {
          connection.from = to;
        } else {
          connection.to.push_back(to);
        }
      }
    }
  }
  return connection;
}

int read_connections(
    const std::vector<std::string>& lines, std::vector<Connection>& out
) {
  int vertex_count = 0;
  out.reserve(lines.size());
  for (const auto& line : lines) {
    if (line.empty()) continue;
    auto conn = parse_line(line);
    vertex_count =
        max(vertex_count,
            max(conn.from, *std::max_element(conn.to.begin(), conn.to.end())));
    out.push_back(conn);
  }
  return vertex_count;
}

std::vector<std::vector<bool>> build_neighbour_matrix(
    const std::vector<Connection>& connections, int vertex_count
) {
  const int size = vertex_count + 1;
  std::vector<std::vector<bool>> matrix(size, std::vector<bool>(size, false));
  for (const auto& [from, neighbours] : connections) {
    for (auto to : neighbours) {
      matrix[from][to] = true;
      matrix[to][from] = true;
    }
  };
  return matrix;
}

void print_neighbour_matrix(const std::vector<std::vector<bool>>& matrix) {
  std::cout << "\nNeighbourhood matrix\n";
  for (size_t row = 0; row < matrix.size(); ++row) {
    for (size_t col = 0; col < matrix.front().size(); ++col) {
      if (row == 0) {
        std::cout << col << " ";
      } else if (col == 0) {
        std::cout << row << " ";
      } else {
        std::cout << matrix[row][col] << " ";
      }
    }
    std::cout << "\n";
  }
  std::cout << "====================\n";
}

vector<int> find_corners(const std::vector<std::vector<bool>>& matrix) {
  vector<int> corners;
  corners.reserve(4);
  for (size_t vertex = 1; vertex < matrix.size(); ++vertex) {
    // TODO
  }
  return corners;
}

long long part1(const std::vector<std::string>& lines) {
  (void)lines;

  std::vector<Connection> connections;
  auto vertex_count = read_connections(lines, connections);
  auto matrix = build_neighbour_matrix(connections, vertex_count);
  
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
