#include <iostream>
#include <queue>

int main() {
  int N;
  std::cin >> N;

  std::priority_queue<std::pair<long long, std::string>> pq;

  for (int i = 0; i < N; ++i) {
    std::string cmd;
    std::cin >> cmd;
    if (cmd == "SALE") {
      auto [price, name] = pq.top(); pq.pop();
      std::cout << price << " " << name << "\n";
    } else {
      std::string name; long long price;
      std::cin >> name >> price;
      pq.push({price, name});
    }
  }
}