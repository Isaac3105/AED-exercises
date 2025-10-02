#include <iostream>
#include <vector>

int main(){
  int n, temp, atual, max_elem, res;
  bool all_neg = true;
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    if (all_neg && temp > 0) all_neg = false;
    
    if (i == 0){
      max_elem = temp;
      res = temp;
      atual = temp;
    } else{
      atual += temp;
    }
    
    if(temp > max_elem) max_elem = temp;
    if(atual <= 0) atual = 0;
    if(atual > res) res = atual;
  }
  res = !all_neg ? res : max_elem;
  std::cout << res << std::endl;
  
}