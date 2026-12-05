#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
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

array<Button, 6> buttons = {
    Button(Type::Append, 9),
    Button(Type::Multiply, 9),
    Button(Type::Divide, 2),
    Button(Type::Replace, 1, 9),
    Button(Type::Oct),
    Button(Type::Backspace),
};

std::string dec_to_oct(long long dec) {
  std::ostringstream oss;
  oss << std::oct << dec;
  return oss.str();
}

std::string process(const std::string& input, const Button& button) {
  switch(button.type) {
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
      if (input == "") return input;
      std::string cpy = input;
      cpy.pop_back();
      return cpy;
    }
  }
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
    std::cout << "result   = " << part1(lines) << '\n';
  }
  {
    std::cout << "\n====== Part 2 ======\n";
    ScopedTimeLog log("");
    std::cout << "result   = " << part2(lines) << '\n';
  }
  return 0;
}
