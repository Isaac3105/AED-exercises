#include <iostream>
#include <algorithm>
#include <vector>

int num_bits(int num) {
  int res = 0;
  while (num != 0){
    res += num & 1;
    num >>= 1;
  }
  return res;
}

bool custom (int a, int b) {
  if (num_bits(a) < num_bits(b)) return false;
  else if(num_bits(a) > num_bits(b)) return true;
  else return a <= b;
}

int main() {
  int n, temp;
  std::vector<int> nums = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  std::sort(nums.begin(), nums.end(), custom);
  for (int i = 0; i < n; i++){
    std::cout << nums[i] << std::endl;
  }
  
}