#include <iostream>
#include <vector>

int binary_search(const std::vector<long long>& nums, long long obj, long long low, long long high){
  if (low > high) {
    return -1;
  }
  
  long long middle = low + (high - low) / 2;
  
  if (nums[middle] == obj){
    return middle;
  } else if (nums[middle] < obj){
    return binary_search(nums, obj, middle + 1, high);
  } else {
    return binary_search(nums, obj, low, middle - 1);
  }
}

int main(){
  std::vector<long long> nums = {};
  std::vector<long long> res = {};
  int n;
  long long temp;
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin>>temp;
    res.push_back(binary_search(nums, temp, 0, nums.size() - 1));
  }
  for (size_t i = 0; i < res.size(); i++){
    std::cout << res[i] << std::endl; 
  }
  
}