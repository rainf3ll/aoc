#include <fstream>
#include <iostream>
#include <stdint.h>
#include <vector>

void get(const std::string &filename, std::vector<std::string> &data) {
  std::ifstream file(filename);

  std::string line;
  while (std::getline(file, line)) {
    data.push_back(line);
  }
}

uint64_t
super_duper_password_solver(const std::string &password,
                            const size_t uniq_letter_count,
                            const std::vector<size_t> &letter_positions) {
  uint64_t answer = uniq_letter_count;
  size_t TERROR_BOUND = password.length();

  while (answer <= TERROR_BOUND) {
    bool valid = 1;
    for (const auto &pos : letter_positions) {
      char ltr = password[pos];
      size_t start = pos % answer;
      for (size_t i = start; i < TERROR_BOUND; i += answer) {
        if (password[i] == '?' || password[i] == ltr) {
          continue;
        }
        valid = 0;
        break;
      }

      if (!valid) {
        break;
      }
    }

    if (valid) {
      break;
    }

    answer++;
  }

  return answer;
}

uint64_t silver(const std::vector<std::string> &in) {
  uint64_t solve = 0;

  for (const auto &str : in) {
    size_t len = str.length();
    size_t letters = 0;
    std::vector<size_t> positions_of_letters;
    positions_of_letters.reserve(len);

    for (size_t i = 0; i < len; i++) {
      if (str[i] == '?') {
        continue;
      }
      letters++;
      positions_of_letters.push_back(i);
    }

    if (letters < 2) {
      solve++;
      continue;
    }

    std::string uniquified = str;
    std::sort(uniquified.begin(), uniquified.end());
    uniquified.erase(std::unique(uniquified.begin(), uniquified.end()),
                     uniquified.end());

    size_t uniq_letters = uniquified.size();
    if (uniquified[0] == '?') {
      uniq_letters--; // YOU DONT COUNT.
    }

    solve +=
        super_duper_password_solver(str, uniq_letters, positions_of_letters);
  }

  return solve;
}

uint64_t gold(const std::vector<std::string> &in) {
  std::string one_barcode;

  for (const auto &s : in) {
    one_barcode += s;
  }

  size_t len = one_barcode.length();
  size_t letters = 0;
  std::vector<size_t> positions_of_letters;
  positions_of_letters.reserve(len);

  for (size_t i = 0; i < len; i++) {
    if (one_barcode[i] == '?') {
      continue;
    }
    letters++;
    positions_of_letters.push_back(i);
  }

  return super_duper_password_solver(one_barcode, 6, positions_of_letters);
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
