#include <algorithm>
#include <cassert>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <queue>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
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

std::vector<Connection> read_connections(const std::vector<std::string>& lines) {
  std::vector<Connection> out;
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
  return out;
}

std::unordered_map<int, std::unordered_set<int>> build_neighbour_list(
    const std::vector<Connection>& connections
) {
  std::unordered_map<int, std::unordered_set<int>> list;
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

vector<int> find_corners(const std::unordered_map<int, std::unordered_set<int>>& list) {
  vector<int> corners;
  corners.reserve(4);
  for (const auto& [vertex, neighbours] : list) {
    if (neighbours.size() == 2) {
      corners.push_back(vertex);
    }
  }
  return corners;
}

std::vector<int> find_all_vertices_distant_from(
    const int from,
    const int distance,
    const std::unordered_map<int, std::unordered_set<int>>& neighbour_list
) {
  std::vector<int> results;
  std::queue<int> q;
  std::unordered_set<int> visited;
  visited.insert(from);

  q.push(from);
  int depth = 0;

  while (!q.empty() && depth <= distance) {
    auto size = q.size();
    while (size--) {
      int vertex = q.front();
      q.pop();

      if (depth == distance) {
        results.push_back(vertex);
      }

      const auto& neighbours = neighbour_list.at(vertex);
      for (auto n : neighbours) {
        if (!visited.contains(n)) {
          q.push(n);
          visited.insert(n);
        }
      }
    }
    ++depth;
  }

  return results;
}

int distance_from_to(
    int from,
    int to,
    const std::unordered_map<int, std::unordered_set<int>>& neighbour_list
) {
  if (from == to) return 0;

  std::queue<int> q;
  std::unordered_set<int> visited;
  visited.insert(from);

  q.push(from);
  int distance = 0;

  while (!q.empty()) {
    auto size = q.size();
    while (size--) {
      int vertex = q.front();
      q.pop();

      if (vertex == to) {
        return distance;
      }

      const auto& neighbours = neighbour_list.at(vertex);
      for (auto n : neighbours) {
        if (!visited.contains(n)) {
          q.push(n);
          visited.insert(n);
        }
      }
    }
    ++distance;
  }
  return -1;
}

using Point = std::pair<int, int>;

std::set<Point> ring(const Point& pt, int distance) {
  std::set<Point> results;
  int x = pt.first - distance;
  int y = pt.second;
  for (int i = 0; i < distance; ++i) results.insert({x++, y++});
  for (int i = 0; i < distance; ++i) results.insert({x++, y--});
  for (int i = 0; i < distance; ++i) results.insert({x--, y--});
  for (int i = 0; i < distance; ++i) results.insert({x--, y++});
  return results;
}

std::set<Point> intersect(const std::set<Point>& a, const std::set<Point>& b) {
  std::set<Point> result;
  std::set_intersection(
      a.begin(), a.end(), b.begin(), b.end(), std::inserter(result, result.begin())
  );
  return result;
}

long long part1(const std::vector<std::string>& lines) {
  const auto connections = read_connections(lines);
  const auto neighbour_list = build_neighbour_list(connections);
  const auto corners = find_corners(neighbour_list);
  assert(corners.size() == 4);

  const auto square_size = (int)sqrt(neighbour_list.size());
  const auto distance_to_center = square_size - 1;

  std::unordered_map<int, int> vertex_ocurrences;
  for (auto corner : corners) {
    const auto vertices =
        find_all_vertices_distant_from(corner, distance_to_center, neighbour_list);

    for (auto vertex : vertices) {
      int count = ++vertex_ocurrences[vertex];
      if (count == 4) {
        return vertex;
      }
    }
  }

  return -1;
}

long long part2(const std::vector<std::string>& lines) {
  const auto connections = read_connections(lines);
  const auto neighbour_list = build_neighbour_list(connections);

  // const auto target_vertex = 7;
  // const Point point_1{11, 20};
  // const Point point_2{10, 22};
  // const Point point_3{12, 20};


  const auto target_vertex = 2026;
  const Point point_1{47, 30};
  const Point point_2{29, 59};
  const Point point_3{56, 35};

  const auto dist_1 = distance_from_to(1, target_vertex, neighbour_list);
  const auto dist_2 = distance_from_to(2, target_vertex, neighbour_list);
  const auto dist_3 = distance_from_to(3, target_vertex, neighbour_list);

  auto ring_1 = ring(point_1, dist_1);
  auto ring_2 = ring(point_2, dist_2);
  auto ring_3 = ring(point_3, dist_3);

  auto common = intersect(intersect(ring_1, ring_2), ring_3);
  for (const auto& [x, y] : common) {
    std::cout << "(" << x << "," << y << ")\n";
  }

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
