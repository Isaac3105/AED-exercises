#include <iostream>
#include <vector>
#include <algorithm>

int binary_search(int num, const std::vector<int> &nums){
  auto res = std::lower_bound(nums.begin(), nums.end(), num);
  return res == nums.end() ? -1 : res - nums.begin();
}


int main(){
  int n, temp;
  std::vector<int> nums = {};

  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    std::cout << binary_search(temp, nums) << std::endl;
  }  
}