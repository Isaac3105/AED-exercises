#include <iostream>
#include <vector>
#include <set>

int main(){
  int c, b;
  std::set<int> stickers;
  std::set<int> newer;

  std::cin >> c;

  for (int i = 0; i < c; i++){
    std::cin >> b;
    stickers.insert(b);
  }

  size_t size = stickers.size();
  std::cin >> b;
  for (int i = 0; i < b; i++){
    std::cin >> c;
    stickers.insert(c);
    if (stickers.size() != size) newer.insert(c);
    size = stickers.size();
  }
  std::cout << newer.size() << std::endl;
  if (newer.size() != 0){
    int index = 0;
    for (int i : newer){
      if(!index) {
        std::cout << i; 
        index++; 
        continue;
      }
      std::cout << " " << i;
    }
    std::cout << std::endl;
  }
  
  
}