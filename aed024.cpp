#include <iostream>
#include <algorithm>
#include <vector>

int main(){
  int n, k, temp, res = 0;
  std::vector<int> childrem;
  std::cin >> n >> k;
  
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    childrem.push_back(temp);
  }

  std::sort(childrem.begin(), childrem.end());

  int left = 0;
  int right = n;
  int num;

  while(left < right){
    num = 1;
    right--;
    temp = childrem[right];
    while (temp < k && num < 3){
      temp += childrem[left];
      num++;
      left++;
    }
    if (temp > k || num > 2){
      left--;
      num--;
      temp -= childrem[left];
    }
    res++;
  }

  std::cout << res << std::endl;
}