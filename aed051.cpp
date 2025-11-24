#include <iostream>
#include <map>

int main(){
  int n, temp;
  std::map<int, int> mapa;

  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp;
    if (mapa[temp]) mapa[temp]++;
    else mapa[temp] = 1;
  }
  
  int res = 0;
  for (auto i : mapa){
    if (i.first > i.second) res += i.second;

    else if (i.first < i.second) res += i.second - i.first;
  }
  std::cout << res << std::endl;
  

}