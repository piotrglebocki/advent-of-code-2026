#include <_types/_locale_t.h>

#include <cassert>
#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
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

unordered_map<Key, Point> cache;
unordered_set<Key> visited;

struct Relation {
  virtual void print(const std::string&) const = 0;

  virtual std::optional<Point> resolve(KeyRelationsMap& krm) = 0;
};

struct At : public Relation {
  int x;
  int y;

  At(int a, int b) : x(a), y(b) {}

  void print(const std::string& key) const override {
    std::cout << key << " is at (" << x << "," << y << ")\n";
  }

  virtual std::optional<Point> resolve(KeyRelationsMap& krm) override {
    return Point{.x = x, .y = y};
  }
};

struct From : public Relation {
  int dx;
  int dy;
  Key ref;

  From(int a, int b, std::string r) : dx(a), dy(b), ref(std::move(r)) {}

  void print(const std::string& key) const override {
    std::cout << key << " is (" << dx << "," << dy << ") from " << ref << "\n";
  }

  virtual std::optional<Point> resolve(KeyRelationsMap& krm) override {
    if (!krm.contains(ref)) {
      return nullopt;
    }

    if (visited.count(ref)) return nullopt;
    visited.insert(ref);

    std::optional<Point> pt =
        (cache.count(ref) != 0) ? make_optional(cache[ref]) : nullopt;

    if (!pt) {
      const auto& relations = krm[ref];
      for (const auto& rel : relations) {
        pt = rel->resolve(krm);
        if (pt.has_value()) {
          cache[ref] = *pt;
          break;
        }
      }
    }

    if (pt) {
      return Point{.x = pt->x + dx, .y = pt->y + dy};
    }
    return std::nullopt;
  }
};

struct Between : public Relation {
  Key A;
  Key B;

  Between(std::string a, std::string b) : A(std::move(a)), B(std::move(b)) {}

  void print(const std::string& key) const override {
    std::cout << key << " is between " << A << " and " << B << "\n";
  }

  virtual std::optional<Point> resolve(KeyRelationsMap& krm) override {
    if (!krm.contains(A) || !krm.contains(B)) {
      return nullopt;
    }

    if (visited.count(A) && visited.count(B)) return nullopt;
    visited.insert(A);
    visited.insert(B);

    std::optional<Point> pt_a = (cache.count(A) != 0) ? make_optional(cache[A]) : nullopt;
    std::optional<Point> pt_b = (cache.count(B) != 0) ? make_optional(cache[B]) : nullopt;

    if (!pt_a) {
      for (const auto& rel : krm[A]) {
        auto pt = rel->resolve(krm);
        if (pt.has_value()) {
          cache[A] = *pt;
          pt_a = pt;
          break;
        }
      }
    }
    if (!pt_b) {
      for (const auto& rel : krm[B]) {
        auto pt = rel->resolve(krm);
        if (pt.has_value()) {
          cache[B] = *pt;
          pt_b = pt;
          break;
        }
      }
    }

    if (pt_a.has_value() && pt_b.has_value()) {
      return Point{.x = (pt_a->x + pt_b->x) / 2, .y = (pt_a->y + pt_b->y) / 2};
    }
    return nullopt;
  }
};

std::vector<std::pair<Key, Relation*>> parse_line(const std::string& line) {
  const auto words = split(line, ' ');
  const auto size = words.size();
  assert(4 <= size && size <= 6);

  const Key& key = words[0];

  switch (size) {
    case 4: {
      auto numbers = split(words.back(), ',');
      assert(numbers.size() == 2);

      return {{
          key,
          new At(stoi(numbers[0]), stoi(numbers[1])),
      }};
    };
    case 5: {
      auto numbers = split(words[2], ',');
      assert(numbers.size() == 2);
      return {
          {key, new From(stoi(numbers[0]), stoi(numbers[1]), words[4])},
          {words[4], new From(-stoi(numbers[0]), -stoi(numbers[1]), key)}
      };
    }
    case 6: {
      return {{key, new Between(words[3], words[5])}};
    }
  }
}

KeyRelationsMap parse_lines(const std::vector<std::string>& lines) {
  KeyRelationsMap key_to_relations;
  for (const auto& line : lines) {
    const auto& list = parse_line(line);
    for (const auto& [key, relation] : list) {
      key_to_relations[key].push_back(relation);
    }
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
  cache.clear();
  auto krm = parse_lines(lines);
  const auto& pt = krm.at("SHOVEL").front()->resolve(krm);
  if (pt.has_value()) {
    cout << pt->x << "," << pt->y << "\n";
  } else {
    cout << "NOT Found \n";
  }
  return 0;
}

// Every line is a linear equation over unknown locations (x and y share the
// coefficients, only the right-hand sides differ):
//   K is at c          ->  K = c
//   K is d from R      ->  K - R = d
//   K is between A, B  ->  2K - A - B = 0
long long part2(const std::vector<std::string>& lines) {
  std::unordered_map<Key, int> index;
  auto id = [&](const Key& key) {
    return index.try_emplace(key, static_cast<int>(index.size())).first->second;
  };

  struct Equation {
    std::vector<std::pair<int, double>> coefs;
    double x;
    double y;
  };
  std::vector<Equation> equations;
  for (const auto& line : lines) {
    if (line.empty()) {
      continue;
    }
    const auto words = split(line, ' ');
    switch (words.size()) {
      case 4: {
        const auto n = split(words[3], ',');
        equations.push_back({{{id(words[0]), 1}}, stod(n[0]), stod(n[1])});
        break;
      }
      case 5: {
        const auto n = split(words[2], ',');
        equations.push_back(
            {{{id(words[0]), 1}, {id(words[4]), -1}}, stod(n[0]), stod(n[1])});
        break;
      }
      case 6:
        equations.push_back(
            {{{id(words[0]), 2}, {id(words[3]), -1}, {id(words[5]), -1}}, 0, 0});
        break;
    }
  }

  const auto target = index.find("X");
  if (target == index.end()) {
    cout << "NOT Found \n";
    return 0;
  }

  const int n = static_cast<int>(index.size());
  const int m = static_cast<int>(equations.size());
  const int rhs_x = n;
  const int rhs_y = n + 1;
  std::vector<std::vector<double>> a(m, std::vector<double>(n + 2, 0.0));
  for (int r = 0; r < m; ++r) {
    for (const auto& [col, coef] : equations[r].coefs) {
      a[r][col] += coef;
    }
    a[r][rhs_x] = equations[r].x;
    a[r][rhs_y] = equations[r].y;
  }

  // Gauss-Jordan elimination to reduced row echelon form.
  constexpr double kEps = 1e-9;
  std::vector<int> pivot_row(n, -1);
  int row = 0;
  for (int col = 0; col < n && row < m; ++col) {
    int best = row;
    for (int r = row + 1; r < m; ++r) {
      if (std::fabs(a[r][col]) > std::fabs(a[best][col])) {
        best = r;
      }
    }
    if (std::fabs(a[best][col]) < kEps) {
      continue;
    }
    std::swap(a[row], a[best]);
    const double p = a[row][col];
    for (int c = col; c < n + 2; ++c) {
      a[row][c] /= p;
    }
    for (int r = 0; r < m; ++r) {
      if (r == row || std::fabs(a[r][col]) < kEps) {
        continue;
      }
      const double f = a[r][col];
      for (int c = col; c < n + 2; ++c) {
        a[r][c] -= f * a[row][c];
      }
    }
    pivot_row[col] = row++;
  }

  // X is determined only if its row does not depend on any free variable.
  const int r = pivot_row[target->second];
  bool determined = r != -1;
  for (int c = 0; determined && c < n; ++c) {
    if (pivot_row[c] == -1 && std::fabs(a[r][c]) > kEps) {
      determined = false;
    }
  }
  if (!determined) {
    cout << "NOT Found \n";
    return 0;
  }

  cout << std::llround(a[r][rhs_x]) << "," << std::llround(a[r][rhs_y]) << "\n";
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
