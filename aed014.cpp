#include <iostream>
#include <vector>

long long sum(const std::vector<long long> &a){
  long long res = 0;
  for (size_t i = 0; i < a.size(); i++){
    res += a[i];
  }
  return res;
}

bool is_possible(const std::vector<long long> &a, long obj, int parts){
  long atual = 0;
  long parts_atual = 0;
  size_t index = 0;
  while (index != a.size()){
    if (parts_atual >= parts) return false;
    
    if (atual + a[index] > obj){
      atual = 0;
      parts_atual++;
      continue;
    }
    atual += a[index];
    index++;
  }
  return true;
}

int main(){
  int n, temp;
  std::vector<long long> dist = {};
  std::vector<long long> res = {};
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    dist.push_back(temp);
  }
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    if (temp == 1){
      res.push_back(sum(dist));
      continue;
    }
    
    for (long i = sum(dist)/dist.size(); i < (long) sum(dist); i++){
      if (is_possible(dist,i,temp)) {res.push_back(i++); break;}
    }
  }

  for (size_t i = 0; i < res.size(); i++){
    std::cout << res[i] <<std::endl;
  }
}