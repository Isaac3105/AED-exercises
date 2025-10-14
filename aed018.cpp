#include <iostream>
#include <vector>

void merge(std::vector<long> &nums, int left, int mid, int right){
  std::vector<long> L(nums.begin() + left, nums.begin() + mid + 1);
  std::vector<long> R(nums.begin() + mid + 1, nums.begin() + right + 1);
  
  int i = 0;
  int j = 0;
  int k = left;
  
  while (i < (int)L.size() && j < (int)R.size()){
    if (L[i] <= R[j]){
      nums[k] = L[i];
      i++;
    } else {
      nums[k] = R[j];
      j++;
    }
    k++;
  }
  
  while (i < (int)L.size()){
    nums[k] = L[i];
    i++;
    k++;
  }
  
  while (j < (int)R.size()){
    nums[k] = R[j];
    j++;
    k++;
  }
}

void mergeSort(std::vector<long> &nums, int left, int right){
  if (left < right){
    int mid = left + (right - left) / 2;
    
    mergeSort(nums, left, mid);
    
    mergeSort(nums, mid + 1, right);
    
    merge(nums, left, mid, right);
  }
}

void sort(std::vector<long> &nums){
  if (nums.empty()) return;
  mergeSort(nums, 0, nums.size() - 1);
}

int main(){
  int n, q;
  long temp;
  std::vector<long> nums = {};
  std::cin >> n >> q;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    nums.push_back(temp);
  }
  
  sort(nums);

  for (int i = nums.size() - 1; i >= (int)(nums.size() - q) && i >= 0; i--){
    std::cout << nums[i] << std::endl;
  }
}