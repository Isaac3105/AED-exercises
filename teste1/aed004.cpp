#include <iostream>
#include <vector>

std::string prime_factorization(int num){
  std::string res = std::to_string(num) + "=";
  
  while(num % 2 == 0){
    res += "2*";
    num /= 2;
  }
  
  for(int i = 3; i * i <= num; i += 2){
    while(num % i == 0){
      res += std::to_string(i) + "*";
      num /= i;
    }
  }
  
  if(num > 1){
    res += std::to_string(num) + "*";
  }
  
  res = res.substr(0, res.length()-1);
  return res;
}

int main(){
  size_t n, temp;

  std::cin >> n;

  for (size_t i = 0; i < n; i++){
    std::cin >> temp;
    std::cout << prime_factorization(temp) << std::endl;
  }
  
}