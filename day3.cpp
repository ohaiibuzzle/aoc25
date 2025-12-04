#include <iostream>
#include <string>
#include <vector>

void process_banks(const std::vector<std::string> &banks) {
  int ans = 0;
  for (const auto &bank : banks) {
    // Find the two digits in order that would form the largest number
    //   98  7654321111111 -> 98
    //  8 1111111111111 9  -> 89
    // 2342342342342  78   -> 78
    // 818181 9 1111 2 111 -> 92

    int n = bank.size();

    // two pointers to find the best pair
    int best_first = -1;
    int best_second = -1;

    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        if (isdigit(bank[i]) && isdigit(bank[j])) {
          int first = bank[i] - '0';
          int second = bank[j] - '0';

          if (first > best_first ||
              (first == best_first && second > best_second)) {
            best_first = first;
            best_second = second;
          }
        }
      }
    }
    ans += best_first * 10 + best_second;
  }

  std::cout << "Total sum of best pairs: " << ans << std::endl;
}

int main() {
  std::vector<std::string> banks;
  std::string s;

  while (std::getline(std::cin, s)) {
    banks.push_back(s);
  }

  process_banks(banks);

  return 0;
}