#include <iostream>
#include <vector>
#include <algorithm>

int main(){
  int n, temp, temp2;
  std::vector<int> nums = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp >> temp2;
    auto low = std::lower_bound(nums.begin(),nums.end(), temp);
    auto high = std::upper_bound(nums.begin(),nums.end(), temp2);
    std::cout << high - low << std::endl;
  }
}