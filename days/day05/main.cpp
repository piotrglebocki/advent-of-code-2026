#include <algorithm>
#include <array>
#include <cassert>
#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

enum class Type { Append, Multiply, Divide, Oct, Replace, Backspace };

struct Button {
  Type type;
  int num;
  int second_num;

  Button(Type t) : type(t) {}
  Button(Type t, int n) : type(t), num(n) {}
  Button(Type t, int n, int sn) : type(t), num(n), second_num(sn) {}
};

// example buttons
// array<Button, 6> buttons = {
//     Button(Type::Append, 9),
//     Button(Type::Multiply, 9),
//     Button(Type::Divide, 2),
//     Button(Type::Replace, 1, 9),
//     Button(Type::Oct),
//     Button(Type::Backspace),
// };

// puzzle buttons
//[/3] [1->9] [oct] [*5] [2] [0->9] [3] [bksp] [*9]
array<Button, 9> buttons = {
    Button(Type::Divide, 3),
    Button(Type::Replace, 1, 9),
    Button(Type::Oct),
    Button(Type::Multiply, 5),
    Button(Type::Append, 2),
    Button(Type::Replace, 0, 9),
    Button(Type::Append, 3),
    Button(Type::Backspace),
    Button(Type::Multiply, 9),
};

std::string dec_to_oct(long long dec) {
  std::ostringstream oss;
  oss << std::oct << dec;
  return oss.str();
}

std::string process(const std::string& input, const Button& button) {
  switch (button.type) {
    case Type::Append: {
      return (input == "0" ? "" : input) + to_string(button.num);
    }
    case Type::Multiply: {
      auto val = stoll(input);
      return to_string(val * button.num);
    }
    case Type::Divide: {
      auto val = stoll(input);
      return to_string(val / button.num);
    }
    case Type::Replace: {
      std::string cpy = input;
      std::replace(cpy.begin(), cpy.end(), '0' + button.num, '0' + button.second_num);
      return cpy;
    }
    case Type::Oct: {
      return dec_to_oct(stoll(input));
    }
    case Type::Backspace: {
      if (input == "0") return input;
      if (input.size() == 1) return "0";
      std::string cpy = input;
      cpy.pop_back();
      return cpy;
    }
  }
}

void find_possible_numbers(std::string input, int depth, unordered_set<int>& results) {
  if (depth == 3) return;

  for (const auto& button : buttons) {
    std::string out = process(input, button);
    results.insert(stoi(out));
    find_possible_numbers(out, depth + 1, results);
  }
}

long long part1(const std::vector<std::string>& lines) {
  (void)lines;
  unordered_set<int> results;
  find_possible_numbers("0", 0, results);
  long long sum = 0;
  for (auto num : results) {
    sum += num;
  }
  return sum;
}

unordered_set<std::string> visited;

void find_possible_4_digits_numbers(std::string input, unordered_set<int>& results) {
  assert(!input.empty());

  if (visited.contains(input)) {
    return;
  }
  visited.insert(input);

  for (const auto& button : buttons) {
    std::string out = process(input, button);
    if (out.size() <= 4) {
      results.insert(stoi(out));
      find_possible_4_digits_numbers(out, results);
    }
  }
}

long long part2(const std::vector<std::string>& lines) {
  (void)lines;
  unordered_set<int> results;
  find_possible_4_digits_numbers("0", results);
  long long sum = 0;
  for (auto num : results) {
    sum += num;
  }
  return sum;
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
