#include <iostream>
#include <vector>

int main(){
  int n, temp, temp2, p;
  std::vector<int> energ;
  std::cin >> n;
  for(int i = 0; i < n; i++){
    std::cin >> temp;
    energ.push_back(temp);
  }

  std::vector<long long> prefix(n + 1, 0);
  for(int i = 0; i < n; i++){
    prefix[i + 1] = prefix[i] + energ[i];
  }
  
  std::cin >> p;
  for(int i = 0; i < p; i++){
    std::cin >> temp >> temp2;
    std::cout << prefix[temp2] - prefix[temp - 1] << std::endl;
  }
}