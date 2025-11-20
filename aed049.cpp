#include <iostream>
#include <set>
#include <map>

int main(){
  int n, temp;
  std::map<int, int> mapa;

  std::cin >> n;

  for (int i = 1; i <= n; i++){
    std::cin >> temp;
    if (!mapa[temp]){
      if(i == 1) std::cout << -1;
      else std::cout << " " << -1;
      mapa[temp] = i;
    } else {
      std::cout << " " << mapa[temp];
      mapa[temp] = i;
    }
  }
  std::cout << std::endl;
}