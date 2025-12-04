#include <iostream>

#define ULL unsigned long long

void computeDataRanges(std::vector<std::pair<ULL, ULL>> &dataRanges) {
  ULL ans = 0;
  for (const auto &range : dataRanges) {
    ULL start = range.first;
    ULL end = range.second;

    for (ULL num = start; num <= end; ++num) {
      std::string strNum = std::to_string(num);
      int strLen = strNum.length();

      for (int len = 1; len <= strLen / 2; ++len) {
        if (strLen % len == 0) {
          std::string pattern = strNum.substr(0, len);
          std::string constructed;
          for (int repeat = 0; repeat < strLen / len; ++repeat) {
            constructed += pattern;
          }
          if (constructed == strNum) {
            ans += num;
            break;
          }
        }
      }
    }
  }
  std::cout << "Sum of repeating numbers: " << ans << std::endl;
}

int main() {
  std::vector<std::pair<ULL, ULL>> dataRanges;
  std::string line;
  std::getline(std::cin, line);

  size_t pos = 0;
  while ((pos = line.find(',')) != std::string::npos) {
    std::string token = line.substr(0, pos);
    size_t dashPos = token.find('-');
    ULL start = std::stoull(token.substr(0, dashPos));
    ULL end = std::stoull(token.substr(dashPos + 1));
    dataRanges.push_back({start, end});
    line.erase(0, pos + 1);
  }
  if (!line.empty()) {
    size_t dashPos = line.find('-');
    ULL start = std::stoull(line.substr(0, dashPos));
    ULL end = std::stoull(line.substr(dashPos + 1));
    dataRanges.push_back({start, end});
  }

  computeDataRanges(dataRanges);
}
