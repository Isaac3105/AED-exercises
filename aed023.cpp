#include <iostream>
#include <algorithm>
#include <vector>

int main(){
  int n, k, temp;
  std::vector<int> choco;
  std::cin >> n >> k;
  
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    choco.push_back(temp);
  }

  std::sort(choco.begin(), choco.end());
  
  if (n == k){
    std::cout << choco[choco.size() - 1] - choco[0] << std::endl;
    return 0;
  }

  int min = 10000;
  for (size_t i = 0; i < choco.size() - k + 1; i++){
    if (choco[i + k - 1] - choco[i] < min){
      min = choco[i + k - 1] - choco[i];
    }
  }

  std::cout << min << std::endl;  
}