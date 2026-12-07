#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_set>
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

std::vector<std::unordered_set<int>> build_neighbour_list(
    const std::vector<Connection>& connections, int vertex_count
) {
  const int size = vertex_count + 1;
  std::vector<std::unordered_set<int>> list(size, std::unordered_set<int>());

  for (const auto& [from, neighbours] : connections) {
    for (auto to : neighbours) {
      list[from].insert(to);
      list[to].insert(from);
    }
  };
  return list;
}

void print_neighbour_list(const std::vector<std::unordered_set<int>>& list) {
  std::cout << "\nNeighbourhood list\n";
  for (size_t i = 1; i < list.size(); ++i) {
    std::cout << i << "->";
    for (auto to : list[i]) {
      std::cout << to << ",";
    }
    std::cout << "\n";
  }
  std::cout << "====================\n";
}

vector<int> find_corners(const std::vector<std::unordered_set<int>>& list) {
  vector<int> corners;
  corners.reserve(4);
  for (int vertex = 1; vertex < list.size(); ++vertex) {
    if (list[vertex].size() == 2) {
      corners.push_back(vertex);
    }
  }
  return corners;
}

long long part1(const std::vector<std::string>& lines) {
  (void)lines;

  std::vector<Connection> connections;
  const auto vertex_count = read_connections(lines, connections);
  const auto neighbour_list = build_neighbour_list(connections, vertex_count);
  const auto corners = find_corners(neighbour_list);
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
