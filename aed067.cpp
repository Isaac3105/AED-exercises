#include <vector>
#include <iostream>
#include <queue>

struct position {
  int x;
  int y;
  int dist;
};

int main() {
  int n, m, l;
  std::vector<int> dists = {};

  std::cin >> l;

  while (l--){
    std::cin >> m >> n;
    
    std::vector<std::vector<char>> mapa(m, std::vector<char>(n));
    std::vector<std::vector<bool>> visited(m, std::vector<bool>(n, false));
    
    std::queue<position> positions;
    position player;
    
    for (int i = 0; i < m; i++){
      for (int j = 0; j < n; j++){
        std::cin >> mapa[i][j];
        if(mapa[i][j] == 'P'){
          player.x = i;
          player.y = j;
          player.dist = 0;
        }
      }
    }
    
    positions.push(player);
    visited[player.x][player.y] = true;
    
    while(!positions.empty()){
      position atual = positions.front();
      positions.pop();
      
      if (mapa[atual.x][atual.y] == 'T'){
        dists.push_back(atual.dist);
        break;
      }
      
      int dx[] = {-1, 0, 1, 0};
      int dy[] = {0, 1, 0, -1};
      
      for (int dir = 0; dir < 4; dir++){
        int nx = atual.x + dx[dir];
        int ny = atual.y + dy[dir];
        
        if (nx >= 0 && nx < m && ny >= 0 && ny < n && !visited[nx][ny] && mapa[nx][ny] != '#'){
          visited[nx][ny] = true;
          positions.push({nx, ny, atual.dist + 1});
        }
      }
    }
    
  }
  
  for (size_t i = 0; i < dists.size(); i++){
    std::cout << dists[i] << std::endl;
  }
  
  return 0;
}