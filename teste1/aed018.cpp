#include <iostream>
#include <vector>
#include <algorithm>

int main() {
  int n, temp, q;
  std::vector<int> nums = {};
  
  std::cin >> n;
  std::cin >> q;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }

  std::sort(nums.begin(), nums.end());

  for (int i = n - 1; i > n - 1 - q; i--){
    std::cout << nums[i] << std::endl;
  }
}