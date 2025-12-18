#include <iostream>
#include <map>


int main(){
  std::string dna, temp;
  int k;
  std::map<std::string, int> mapa;

  std::cin >> k >> dna;

  for (size_t i = 0; i <= dna.size() - k; i++){
    temp = dna.substr(i, k);
    if (mapa[temp]) mapa[temp]++;
    else mapa[temp] = 1;    
  }
  int max = 0;
  std::string key_max;
  int count = 0;
  for (auto e : mapa){
    if (e.second > max) {max = e.second; key_max = e.first; count = 1;}
    else if (e.second == max) {max = e.second; key_max = e.first; count++;}
  }
  
  if (count == 1){
    std::cout << max << std::endl;
    std::cout << key_max << std::endl;
  } else {
    std::cout << max << std::endl;
    std::cout << count << std::endl;
  }
}

