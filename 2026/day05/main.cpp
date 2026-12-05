#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdint.h>
#include <string>
#include <unordered_set>
#include <vector>

void get(const std::string &filename, std::vector<std::string> &data) {
  std::ifstream file(filename);

  std::string line;
  std::getline(file, line);
  std::stringstream ss(line);
  std::string tok;
  while (std::getline(ss, tok, ' ')) {
    std::string conv = tok.substr(1, tok.length() - 2);
    data.push_back(conv);
  }
}

// branch prediction go to hell
void process_input(const std::string &input, std::string &value) {
  if (input == "bksp") {
    if (value.length() > 1) {
      value.pop_back();
    } else {
      value = "0";
    }
    return;
  }

  if (input == "oct") {
    uint64_t convert = std::stoull(value);
    uint64_t converted = 0;
    uint8_t digit = 0;

    while (convert > 0) {
      uint64_t remainder = convert % 8;

      for (uint8_t i = 0; i < digit; i++) {
        remainder *= 10;
      }

      converted += remainder;
      convert /= 8;
      digit++;
    }

    if (converted <= 9999) {
      value = std::to_string(converted);
    }
    return;
  }

  if (input[0] == '*') {
    uint64_t num = std::stoull(value);
    uint64_t multiplier = input[1] - '0';
    num *= multiplier;
    if (num <= 9999) {
      value = std::to_string(num);
    }
    return;
  }

  if (input[0] == '/') {
    uint64_t num = std::stoull(value);
    uint64_t divisor = input[1] - '0';
    num /= divisor;
    value = std::to_string(num);
    return;
  }

  if (input[1] == '-' && input[2] == '>') {
    for (size_t i = 0; i < value.length(); i++) {
      if (value[i] == input[0]) {
        value[i] = input[3];
      }
    }
    return;
  }

  if (value == "0") {
    value = input;
  } else if (value.length() < 4) {
    value += input;
  }
}

uint64_t silver(const std::vector<std::string> &in) {
  uint64_t solve = 0;

  std::unordered_set<uint64_t> visited;
  std::queue<std::pair<std::string, size_t>> pending;

  pending.push({"0", 0});

  while (!pending.empty()) {
    auto [cur, depth] = pending.front();
    pending.pop();

    if (depth == 3) {
      continue;
    }

    for (const auto &instr : in) {
      std::string next = cur;
      process_input(instr, next);

      if (cur == next) {
        continue;
      }

      uint64_t number = std::stoull(next);

      if (visited.insert(number).second) {
        pending.push({next, depth + 1});
      }
    }
  }

  for (const auto &val : visited) {
    solve += val;
  }

  return solve;
}

uint64_t gold(const std::vector<std::string> &in) {
  uint64_t solve = 0;

  std::unordered_set<uint64_t> visited;
  std::queue<std::string> pending;

  pending.push("0");

  while (!pending.empty()) {
    std::string cur = pending.front();
    pending.pop();

    for (const auto &instr : in) {
      std::string next = cur;
      process_input(instr, next);

      if (cur == next) {
        continue;
      }

      uint64_t number = std::stoull(next);

      if (visited.insert(number).second) {
        pending.push(next);
      }
    }
  }

  for (const auto &val : visited) {
    solve += val;
  }

  return solve;
}

int main(int argc, char **argv) {
  std::string filename;

  if (argc == 1) {
    filename = "test.txt";
  } else {
    filename = argv[1];
  }

  std::vector<std::string> data = {};
  get(filename, data);

  std::cout << "Silver: " << silver(data) << std::endl;
  std::cout << "Gold:   " << gold(data) << std::endl;
  return 0;
}
