#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "utils/input_utils.h"
#include "utils/time.h"

namespace {

const vector<char> kAlphabet = {'r', 'o', 'y', 'g', 'b', 'v'};

std::vector<std::string> generate(int n, const std::vector<char>& alphabet) {
  std::vector<std::string> out;
  if (n < 0) return out;

  const size_t k = alphabet.size();

  if (n == 0) {
    out.emplace_back();
    return out;
  }
  if (k == 0) return out;

  std::vector<size_t> idx(n, 0);
  std::string cur(n, alphabet[0]);

  while (true) {
    out.push_back(cur);
    int pos = n - 1;
    while (pos >= 0 && ++idx[pos] == k) {
      idx[pos] = 0;
      cur[pos] = alphabet[0];
      --pos;
    }
    if (pos < 0) break;
    cur[pos] = alphabet[idx[pos]];
  }
  return out;
}

std::vector<std::string> all_possible_patterns(const std::string& pattern) {
  std::vector<std::string> results;

  int gaps = 0;
  for (auto c : pattern) {
    if (c == '?') ++gaps;
  }

  if (gaps == 0) {
    results.push_back(pattern);
  } else {
    const auto& series = generate(gaps, kAlphabet);
    for (const auto& letters : series) {
      std::string p = string(pattern);
      size_t letter_idx = 0;
      for (size_t i = 0; i < p.size(); ++i) {
        if (p[i] == '?') {
          p[i] = letters[letter_idx++];
        }
      }
      results.push_back(std::move(p));
    }
  }

  return results;
}

bool fit(std::string_view text, std::string_view pattern) {
  assert(text.size() == pattern.size());
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] == '?') {
      continue;
    }
    if (text[i] != pattern[i]) {
      return false;
    }
  }
  return true;
}

bool is_matching_pattern(std::string_view barcode, std::string_view pattern) {
  assert(pattern.size() <= barcode.size());
  size_t current_pos = 0;
  while (current_pos + pattern.size() <= barcode.size()) {
    auto text = barcode.substr(current_pos, pattern.size());
    if (!fit(text, pattern)) {
      return false;
    }
    current_pos += pattern.size();
  }

  const int rest_len = barcode.size() - current_pos;
  if (rest_len > 0) {
    auto text = barcode.substr(current_pos, rest_len);
    auto pattern_part = pattern.substr(0, rest_len);
    if (!fit(text, pattern_part)) {
      return false;
    }
  }

  return true;
}

long long min_instructions(const std::string& barcode) {
  int count = 1;
  while (count < barcode.size()) {
    std::cout << "Checking pattern with size : " << count << "\n";
    auto pattern = barcode.substr(0, count);
    auto possible_patterns = all_possible_patterns(pattern);
    for (const auto& p : possible_patterns) {
      if (is_matching_pattern(barcode, p)) {
        return count;
      }
    }
    ++count;
  }
  return count;
}

long long part1(const std::vector<std::string>& lines) {
  long long sum = 0;
  for (const auto& line : lines) {
    sum += min_instructions(line);
  }
  return sum;
}

long long part2(const std::vector<std::string>& lines) {
  std::string barcode = "";
  for (const auto& line : lines) {
    barcode += line;
  }
  std::cout << "Barcode size : " << barcode.size() << "\n";
  return min_instructions(barcode);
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
