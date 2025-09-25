#include <iostream>
#include <vector>

bool is_prime(int num){
  if(num < 2) return false;
  if(num == 2) return true;
  if(num % 2 == 0) return false;
  
  for(int i = 3; i * i <= num; i += 2){
    if(num % i == 0) return false;
  }
  return true;
}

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
  int n, temp;
  std::cin >> n;
  std::vector<std::string> res = {};
  for(int i = 0; i < n; i++){
    std::cin >> temp;
    if(is_prime(temp)){
      res.push_back(std::to_string(temp) + "=" + std::to_string(temp));
    }
    else{
      res.push_back(prime_factorization(temp));
    }
  }
  std::cout << res[0];
  for(int i = 1; i < n; i++){
    std::cout << std::endl << res[i];
  }
  std::cout << std::endl;
}