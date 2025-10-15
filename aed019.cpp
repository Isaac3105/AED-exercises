#include <iostream>
#include <vector>

int count_ones(long num){
  int res = 0;
  while(num != 0){
    if (num % 2 != 0){
      res++;
    }
    num >>= 1;
  }
  return res;
}

void merge(std::vector<long> &nums, int left, int mid, int right){
  std::vector<long> L(nums.begin() + left, nums.begin() + mid + 1);
  std::vector<long> R(nums.begin() + mid + 1, nums.begin() + right + 1);

  int index_l = 0;
  int index_r = 0;
  int index_o = left;

  while (index_l < (int)L.size() && index_r < (int)R.size()){
    int ones_l = count_ones(L[index_l]);
    int ones_r = count_ones(R[index_r]);
    if (ones_l < ones_r){
      nums[index_o] = R[index_r];
      index_r++;
    } else if(ones_l > ones_r){
      nums[index_o] = L[index_l];
      index_l++;
    } else {
      if (L[index_l] > R[index_r]){
        nums[index_o] = R[index_r];
        index_r++;
      } else {
        nums[index_o] = L[index_l]; 
        index_l++; 
      }
    }
    index_o++;
  }
  
  while (index_l < (int)L.size()){
    nums[index_o] = L[index_l];
    index_l++;
    index_o++;
  }
  
  while (index_r < (int)R.size()){
    nums[index_o] = R[index_r];
    index_r++;
    index_o++;
  }
}

void merge_sort(std::vector<long> &nums, int left, int right){
  if (left < right){
    int mid = left + (right - left) / 2;
    merge_sort(nums, left, mid);
    merge_sort(nums, mid + 1, right);
    merge(nums, left, mid, right);
  }
}



int main(){
  int n;
  long temp;
  std::vector<long> nums = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  merge_sort(nums, 0, nums.size()-1);
  for (long num : nums){
    std::cout << num << std::endl;
  }
  
}
