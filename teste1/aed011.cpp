#include <iostream>
#include <vector>

int binary_search(int low, int high, int num, const std::vector<int> &nums){
  int mid = low + (high - low) / 2;

  if (low > high) return -1;
  
  if (nums[mid] == num) return mid;
  
  if (num < nums[mid]) high = mid - 1;

  else if (num > nums[mid]) low = mid + 1;

  return binary_search(low, high, num, nums);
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
    std::cout << binary_search(0, nums.size() - 1, temp, nums) << std::endl;
  }  
}