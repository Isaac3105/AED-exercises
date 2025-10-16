#include <iostream>
#include <vector>

int binary_search(const std::vector<long> &nums, int left, int right, long obj){
  if (left > right) return -1;

  int mid = left + (right - left) / 2;

  if (nums[mid] < obj){
    left = mid + 1;
  } else if (nums[mid] > obj){
    right = mid - 1;
  } else {
    return mid;
  }
  return binary_search(nums, left, right, obj);
}

void merge(std::vector<long> &times, int left, int mid, int right){
  std::vector<long> L(times.begin() + left, times.begin() + mid + 1);
  std::vector<long> R(times.begin() + mid + 1, times.begin() + right + 1);

  int l = 0;
  int r = 0;
  int t = left;

  while (l < (int)L.size() && r < (int)R.size()){
    if (L[l] <= R[r]){
      times[t] = L[l];
      l++;
    } else{
      times[t] = R[r];
      r++;
    }
    t++;
  }
  
  while ( l < (int)L.size()){
    times[t] = L[l];
    l++;
    t++;
  }

  while ( r < (int)R.size()){
    times[t] = R[r];
    r++;
    t++;
  }
}

void merge_sort(std::vector<long> &times, int left, int right){
  if (left < right){
    int mid = left + (right - left)/2;
    merge_sort(times, left, mid);
    merge_sort(times, mid + 1, right);
    merge(times, left, mid, right);
  }
}

int main(){
  int n;
  long temp, temp2;
  std::vector<long> times = {};
  std::vector<long> arrive = {};
  std::vector<long> leave = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    std::cin >> temp2;
    times.push_back(temp);
    times.push_back(temp2);

    arrive.push_back(temp);
    leave.push_back(temp2);
  }
  merge_sort(times, 0, times.size()-1);
  merge_sort(arrive, 0 ,arrive.size()-1);
  merge_sort(leave, 0 ,leave.size()-1);

  int max = 0;
  int count = 0;
  
  for (size_t i = 0; i < times.size(); i++){
    bool arr = binary_search(arrive, 0, arrive.size()-1, times[i]) != -1;
    count += arr? 1 : -1;
    if (count > max) max = count;
  }
  std::cout << max << std::endl;
}