#include <iostream>
#include <vector>

//binary search for generalized returning both the lower and upper bounds. with a bool to send to the ther binary search

long long binary_search(const std::vector<long long> &nums, long long obj, bool upper, long long low, long long high){
  if (low > high){
    return -1;
  }
  long long middle = low + (high - low)/2;

  if (!upper){    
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
  } else {
    if (nums[middle] <= obj){
      if (middle != (int) nums.size() - 1 && nums[middle + 1] > obj){
        return middle;
      } else if (middle == ((int) nums.size() - 1)){
        return middle;
      } else if(middle != (int) nums.size() - 1 && nums[middle + 1] <= obj) {
        low = middle + 1;
      }
      
    } else{
      high = middle - 1;
    }
  }

  return binary_search(nums, obj, upper, low, high);
}


int main(){
  int n, temp, temp2;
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
    std::cin >> temp2;
    int upper = binary_search(nums, temp2, true, 0, nums.size() - 1);
    int lower = binary_search(nums, temp, false, 0, nums.size() - 1);
    if (lower == -1 || upper == -1){
      res.push_back(0);
    } else{
      res.push_back(upper - lower +1);
    }
    
  }

  for (size_t i = 0; i < res.size(); i++){
    std::cout << res[i] <<std::endl;
  }
}