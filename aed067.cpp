#include <vector>
#include <iostream>

struct position {
  int x;
  int y;
  int dist;
};

int main() {
  int n, m, l;
  char temp;
  std::pair<int, int> player;
  std::pair<int, int> treasure;
  std::vector<std::vector<char>> mapa;  

  std::cin >> l;

  while (l--){
    std::cin  >> m >> n;
    for (size_t i = 0; i < m; i++){
      std::vector<char> linha;
      for (size_t j = 0; j < n; j++){
        std::cin >> temp;
        if(temp == 'P') player = {i, j};
        if(temp == 'T') treasure = {i, j};
        linha.push_back(temp);
      }
      mapa.push_back(linha);
    }

  }
  
  return 0;
}