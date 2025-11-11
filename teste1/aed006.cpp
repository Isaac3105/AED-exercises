#include <iostream>
#include <vector>

int main() {
  size_t n, temp2, temp;
  std::vector<size_t> somas = {0};
  std::cin >> n;

  size_t soma = 0;
  for (size_t i = 0; i < n; i++){
    std::cin >> temp;
    soma += temp;
    somas.push_back(soma);
  }
  std::cin >> n;

  for (size_t i = 0; i < n; i++){
    std::cin >> temp >> temp2;
    size_t res = somas[temp2] - somas[temp - 1];
    std::cout << res << std::endl;
  }  
}