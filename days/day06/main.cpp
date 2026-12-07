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

std::vector<Connection> read_connections(const std::vector<std::string>& lines) {
  std::vector<Connection> connections;
  connections.reserve(lines.size());
  for (const auto& line : lines) {
    if (line.empty()) continue;
    connections.push_back(parse_line(line));
  }
  return connections;
}

long long part1(const std::vector<std::string>& lines) {
  (void)lines;
  const auto connections = read_connections(lines);
  for (const auto& conn : connections) {
    conn.print();
  }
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
