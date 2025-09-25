#include <iostream>
#include <vector>


int main(){
  int n, temp;
  std::cin >> n;
  std::vector<int> res = {};
  for(int i = 0; i < n; i++){
    std::cin >> temp;
    if(is_prime(temp)){res.push_back(temp);}
    else{
      
    }

  }
}

std::string prime_factorization(int num){
  int prime;
  if (num % prime){
    
  }
  
}

bool is_prime(int num){
  int current = 2;
  while(num % current != 0 && current*current <= num){
    current++;
  }
  return current*current > num;
}