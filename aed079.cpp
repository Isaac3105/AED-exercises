#include <iostream>
#include <vector>

int main(){
  size_t n, temp;
  std::cin >> n;
  for (size_t i = 0; i < n; i++){
    size_t size;
    std::cin >> size;
    std::vector<size_t> ar;
    bool isMax = true;
    bool isMin = true;
    for (size_t j = 1; j <= size; j++) {
      std::cin >> temp;
      ar.push_back(temp);
      if(j == 1) continue;
      if(ar[j/2 - 1] < temp) isMax = false;
      else if(ar[j/2 - 1] > temp) isMin = false;
    }
    if(isMax && isMin) std::cout << "max or min heap" << std::endl;
    else if(isMax) std::cout << "max heap" << std::endl;
    else if(isMin) std::cout << "min heap" << std::endl;
    else std::cout << "none" << std::endl;
  }
  
}