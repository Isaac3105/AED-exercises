#include <iostream>
#include <vector>
#include <queue>
#include <functional>

int main(){
  long long n;
  std::cin >> n;
  if (n <= 1) {
    long long tmp;
    if (n == 1) std::cin >> tmp;
    std::cout << 0 << "\n";
    return 0;
  }

  std::priority_queue<long long, std::vector<long long>, std::greater<long long>> pq;
  for (long long i = 0; i < n; ++i) {
    long long x;
    std::cin >> x;
    pq.push(x);
  }

  long long res = 0;
  while (pq.size() > 1) {
    long long a = pq.top(); pq.pop();
    long long b = pq.top(); pq.pop();
    res += a + b;
    pq.push(a + b);
  }

  std::cout << res << std::endl;
}