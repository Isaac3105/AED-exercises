#include <iostream>
#include <vector>
#include <cmath>

int main () {
  int n, temp;
  std::vector<int> nums = {};

  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  int max_sum = nums[0];
  int cur_sum = nums[0];
  for (int i = 1; i < n; i++){
    cur_sum = std::max(nums[i], cur_sum + nums[i]);
    max_sum = std::max(max_sum, cur_sum);
  }
  std::cout << max_sum << std::endl;
}