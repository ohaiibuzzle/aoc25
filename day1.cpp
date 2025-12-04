#include <iostream>
#include <string>
#include <vector>

void compute(std::vector<std::pair<bool, int>> &rotations, int initial) {
  int pos = initial;
  int zeros_count = 0;
  int zeros_pos = 0;

  for (const auto &rotation : rotations) {
    bool direction = rotation.first;
    int amount = rotation.second;

    // Dial wraps around at 0 and 99
    for (int i = 0; i < amount; ++i) {
      if (direction) { // Left
        pos = (pos - 1 + 100) % 100;
      } else { // Right
        pos = (pos + 1) % 100;
      }

      // Count how many times we passed zero
      if ((direction && pos < 0 && pos + 1 >= 0) ||
          (!direction && pos > 0 && pos - 1 <= 0)) {
        zeros_count++;
      }

      // Check if we landed on zero
      if (pos == 0) {
        zeros_pos++;
      }
    }
  }

  std::cout << "Final position: " << pos << std::endl;
  std::cout << "Number of times passed zero: " << zeros_count << std::endl;
  std::cout << "Number of times landed on zero: " << zeros_pos << std::endl;
}

int main() {
  std::vector<std::pair<bool, int>> rotations;
  std::string s;
  while (std::getline(std::cin, s)) {
    bool direction = s[0] == 'L';
    int amount = std::stoi(s.substr(1));
    rotations.push_back({direction, amount});
  }

  compute(rotations, 50);

  return 0;
}