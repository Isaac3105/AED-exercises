#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

int main(){
  int n, temp;
  std::vector<int> nums = {};
  std::vector<int> sums = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }

  for (int i = 0; i < n; i++){
    for (int j = i + 1; j < n; j++){
      sums.push_back(nums[i] + nums[j]);
    }
  }
  
  std::sort(sums.begin(), sums.end());

  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    int pos = std::lower_bound(sums.begin(), sums.end(), temp) - sums.begin();
    
    if (pos == 0) {
      std::cout << sums[0] << std::endl;
    } else if (pos >= (int)sums.size()) {
      std::cout << sums[sums.size() - 1] << std::endl;
    } else {
      int left = sums[pos - 1];
      int right = sums[pos];
      
      int dist_left = std::abs(temp - left);
      int dist_right = std::abs(temp - right);
      
      if (dist_left == dist_right) {
        std::cout << left << " " << right << std::endl;
      } else if (dist_left < dist_right) {
        std::cout << left << std::endl;
      } else {
        std::cout << right << std::endl;
      }
    }
  }
}