#include <iostream>
#include <vector>
#include <algorithm>

std::vector<int> binary_search(int low, int high, const long long &obj, const std::vector<long long> &sums){
  if (low > high) return {-1};

  int middle = low + (high - low) / 2;

  if (middle != 0 && sums[middle] > obj && sums[middle - 1] < obj){
    if (obj - sums[middle - 1] < sums[middle] - obj){
      return {middle - 1};
    }
    else if (obj - sums[middle - 1] > sums[middle] - obj){
      return {middle};
    }
    else{
      return {middle - 1, middle};
    }
  }
  else if (sums[middle] > obj){
    high = middle - 1;
  }
  else if (sums[middle] == obj){
    return {middle};
  }
  else if (middle != (int)sums.size() - 1 && sums[middle] < obj && sums[middle + 1] > obj){
    if (obj - sums[middle] < (int)sums[middle + 1] - obj){
      return {middle};
    }
    else if (obj - sums[middle] > (int)sums[middle + 1] - obj){
      return {middle + 1};
    }
    else{
      return {middle, middle + 1};
    }
  }
  else if (sums[middle] < obj){
    low = middle + 1;
  }
  return binary_search(low, high, obj, sums);
}

int main(){
  int n, temp;
  std::vector<int> atual;
  std::vector<long long> nums = {};
  std::vector<long long> sums = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }

  std::sort(nums.begin(), nums.end());

  for (size_t i = 0; i < nums.size(); i++){
    for (size_t j = i + 1; j < nums.size(); j++){
      sums.push_back(nums[i] + nums[j]);
    }
  }
  std::sort(sums.begin(), sums.end());

  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    atual = binary_search(0, sums.size() - 1, temp, sums);
    if (atual[0] != -1){
      if (atual.size() == 2){
        std::cout << (size_t)sums[atual[0]] << " " << (size_t)sums[atual[1]] << std::endl;
      }
      else{
        std::cout << (size_t)sums[atual[0]] << std::endl;
      }
    }
    else{
      if (temp < sums[0] ){
        std::cout << sums[0] << std::endl;
      } else {
        std::cout << sums[sums.size() - 1]  << std::endl;
      }
    }
  }
}