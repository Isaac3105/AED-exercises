#include <iostream>
#include <vector>

int main() {
  int n, temp;
  bool only_neg = true;
  std::cin >> n;  

  int atual;
  int max_sum;
  int max;

  for (int i = 0; i < n; i++){
    std::cin >> temp;
    if(only_neg && temp > 0) only_neg = false;

    if (i == 0){
      max = temp;
      atual = temp;
      max_sum = temp;
    } else {
      atual += temp;
    }

    if(atual < 0) atual = 0;    
    if(temp > max) max = temp;
    if(atual > max_sum) max_sum = atual;
  }
  std::cout << (only_neg? max : max_sum) << std::endl;
}