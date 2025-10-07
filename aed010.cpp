#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>


std::vector<int> to_vector(long long k){
  std::vector<int> nums;
  while (k != 0){
    nums.push_back(k%10);
    k = k/10;
  }
  return nums;
}

long long to_int(std::vector<int> k){
  long long res = 0;
  for (size_t i = 0; i < k.size(); i++){
    res += k[i]*std::pow(10, i);
  }
  return res;
}

long long sum(std::vector<int> k){
  long long sum = 0;
  for (size_t i = 0; i < k.size(); i++){
    sum += k[i];
  }
  return sum;
}

int main(){
  int n, count, ki, gap;
  size_t index;
  long long ni;
  std::vector<int> niv;
  std::vector<long long> acm;
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> ni >> ki;
    //ni_original = ni;
    ni++;
    niv = to_vector(ni);
    count = sum(niv);
    if(count == ki) {acm.push_back(ni); continue;}
    gap = ki - count;
    index = -1;
    while (gap > 0){
      index++;
      
      if(index >= niv.size()){
        niv.push_back(0);
      }
      
      if(gap + niv[index] >= 9){
        ni += (9 - niv[index]) * pow(10, index);
        gap -= 9 - niv[index];
        niv[index] = 9;
      }
      else {
        ni += gap * pow(10, index);
        niv[index] += gap;
        gap = 0;
      }
    }

    
    /* index = -1;
    while (gap < 0){
      index++;
      
      if(index >= niv.size()){
        niv.push_back(0);
      }
      
      if(gap + niv[index] >= 9){
        ni += (9 - niv[index]) * pow(10, index);
        gap -= 9 - niv[index];
        niv[index] = 9;
      }
      else {
        ni += gap * pow(10, index);
        niv[index] += gap;
        gap = 0;
      }
    }
    acm.push_back(ni);
  } */
  for (size_t i = 0; i < acm.size(); i++){
    std::cout << acm[i] << std::endl;
  }  
}