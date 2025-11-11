#include <iostream>
#include <vector>

int main(){
  int n, k, t, temp, res = 0;
  std::vector<int> river = {};

  std::cin >> n >> k >> t;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    river.push_back(temp);
  }

  int sum = 0;

  for (int i = 0; i < k; i++){
    if (river[i] >= t){
      sum++;
    }
  }
  
  if(sum*2 >= k) res++;

  for (int i = k; i < n; i++){
    sum += - (river[i-k]>=t) + (river[i]>=t);
    if(sum*2 >= k) res++;
  }
  std::cout << res << std::endl;
}
