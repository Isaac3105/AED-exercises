#include <iostream>
#include <vector>

int main(){
  int n, k, t, temp;
  std::vector<int> line;
  std::cin >> n >> k >> t;
  
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    line.push_back(temp >= t ? 1 : 0);
  }
  
  int current_sum = 0;
  for(int i = 0; i < k; i++){
    current_sum += line[i];
  }
  
  int res = 0;
  
  if(current_sum*2 >= k){
    res++;
  }
  
  for(int i = k; i < n; i++){
    current_sum = current_sum - line[i - k] + line[i];  
    if(current_sum*2 >= k){
      res++;
    }
  }
  
  std::cout << res << std::endl;
}