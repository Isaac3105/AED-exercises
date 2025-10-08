#include <iostream>
#include <vector>

long long binary_search(const std::vector<long long> &nums, long long obj, long long low, long long high){
  if (low > high){
    return -1;
  }
  long long middle = low + (high - low)/2;

  if (nums[middle] >= obj){
    if (middle != 0 && nums[middle -1] < obj){
      return middle;
    } else if (middle == 0){
      return middle;
    } else if(middle != 0 && nums[middle -1] >= obj) {
      high = middle - 1;
    }
    
  } else{
    low = middle + 1;
  }
  return binary_search(nums, obj, low, high);
}


int main(){
  int n, temp;
  std::vector<long long> nums = {};
  std::vector<long long> res = {};
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    res.push_back(binary_search(nums, temp, 0, nums.size()-1));
  }

  for (size_t i = 0; i < res.size(); i++){
    std::cout << res[i] <<std::endl;
  }
}