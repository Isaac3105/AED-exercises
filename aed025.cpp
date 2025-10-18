#include <iostream>
#include <algorithm>
#include <vector>

int res = 0;

void merge(std::vector<int> &nums, int left, int mid, int right){
  std::vector<int> L(nums.begin() + left, nums.begin() + mid + 1);
  std::vector<int> R(nums.begin() + mid + 1, nums.begin() + right + 1);

  size_t r = 0, l = 0, n = left;

  while (r < R.size() && l < L.size()){
    if (R[r] < L[l]){
      nums[n] = R[r]; 
      res += L.size() - l;
      r++;
    } else if (R[r] >= L[l]) {
      nums[n] = L[l];
      l++;
    }
    n++;
  }
  while (r < R.size()){
    nums[n] = R[r]; 
    r++;
    n++;
  }
  while (l < L.size()){
    nums[n] = L[l]; 
    l++;
    n++;
  }
}

void merge_sort(std::vector<int> &nums, int left, int right){
  if (left < right){
    int mid = left + (right - left) / 2;
    merge_sort(nums, left, mid);
    merge_sort(nums, mid + 1, right);
    merge(nums, left, mid, right);
  }
}

int main(){
  int n, temp;
  std::vector<int> nums;
  std::cin >> n;
  
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }

  merge_sort(nums, 0, nums.size() - 1);
  
  std::cout << res << std::endl;
}