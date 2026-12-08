#include <_types/_locale_t.h>

#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

struct Point {
  int x;
  int y;
};

struct Relation {};

struct At : public Relation {
  Point point;
};

struct From : public Relation {
  int dx;
  int dy;
  std::string ref;
};

struct Between : public Relation {
  std::string A;
  std::string B;
};

using Key = std::string;

using KeyRelationsMap = std::unordered_map<Key, vector<Relation*>>;

std::pair<Key, Relation*> parse_line(const std::string& line) {
  const auto words = split(line, ' ');
  const auto size = words.size();
  assert(4 <= size && size <= 6);

  const Key& key = words[0];

  switch (size) {
    case 4: {
      auto numbers = split(words.back(), ',');
      assert(numbers.size() == 2);
      Point point{
          .x = stoi(numbers[0]),
          .y = stoi(numbers[1]),
      };
      return {key, new At{.point = point}};
    }
    case 5: {
      auto numbers = split(words[2], ',');
      assert(numbers.size() == 2);
      return {
          key, new From{.dx = stoi(numbers[0]), .dy = stoi(numbers[1]), .ref = words[4]}
      };
    }
    case 6: {
      return {key, new Between{.A = words[3], .B = words[5]}};
    }
  }
}

KeyRelationsMap parse_lines(const std::vector<std::string>& lines) {
  KeyRelationsMap key_to_relations;
  for (const auto& line : lines) {
    const auto& [key, relation] = parse_line(line);
    key_to_relations[key].push_back(relation);
  }
  return key_to_relations;
}

void print_relations(const KeyRelationsMap& key_to_relations) {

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
