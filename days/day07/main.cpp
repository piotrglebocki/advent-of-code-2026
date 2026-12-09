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

using Key = std::string;

struct Relation;

using KeyRelationsMap = std::unordered_map<Key, vector<Relation*>>;

struct Point {
  int x;
  int y;
};

struct Relation {
  virtual void print(const std::string&) const = 0;

  virtual Point resolve(KeyRelationsMap krm) = 0;
};

struct At : public Relation {
  int x;
  int y;

  At(int a, int b) : x(a), y(b) {}

  void print(const std::string& key) const override {
    std::cout << key << " is at (" << x << "," << y << ")\n";
  }

  virtual Point resolve(KeyRelationsMap krm) override {
    return Point{.x = x, .y = y};
  }
};

struct From : public Relation {
  int dx;
  int dy;
  std::string ref;

  From(int a, int b, std::string r) : dx(a), dy(b), ref(std::move(r)) {}

  void print(const std::string& key) const override {
    std::cout << key << " is (" << dx << "," << dy << ") from " << ref << "\n";
  }

  virtual Point resolve(KeyRelationsMap krm) override {
    auto pt = krm[ref].front()->resolve(krm);
    return Point{.x = pt.x + dx, .y = pt.y + dy};
  }
};

struct Between : public Relation {
  std::string A;
  std::string B;

  Between(std::string a, std::string b) : A(std::move(a)), B(std::move(b)) {}

  void print(const std::string& key) const override {
    std::cout << key << " is between " << A << " and " << B << "\n";
  }

  virtual Point resolve(KeyRelationsMap krm) override {
    auto pt_a = krm[A].front()->resolve(krm);
    auto pt_b = krm[B].front()->resolve(krm);
    return Point{.x = (pt_a.x + pt_b.x) / 2, .y = (pt_a.y + pt_b.y) / 2};
  }
};

std::pair<Key, Relation*> parse_line(const std::string& line) {
  const auto words = split(line, ' ');
  const auto size = words.size();
  assert(4 <= size && size <= 6);

  const Key& key = words[0];

  switch (size) {
    case 4: {
      auto numbers = split(words.back(), ',');
      assert(numbers.size() == 2);

      return {
          key,
          new At(stoi(numbers[0]), stoi(numbers[1])),
      };
    };
    case 5: {
      auto numbers = split(words[2], ',');
      assert(numbers.size() == 2);
      return {key, new From(stoi(numbers[0]), stoi(numbers[1]), words[4])};
    }
    case 6: {
      return {key, new Between(words[3], words[5])};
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
  for (const auto& [key, relations] : key_to_relations) {
    for (const auto* rel : relations) {
      rel->print(key);
    }
  }
}

long long part1(const std::vector<std::string>& lines) {
  const auto krm = parse_lines(lines);
  const auto& [x, y] = krm.at("SHOVEL").front()->resolve(krm);
  cout << x << "," << y << "\n";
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
