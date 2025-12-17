#include <iostream>
#include <queue>
#include <map>

int main(){
  int n, temp;
  std::string temp2;
  std::map<std::string, std::pair<int, int>> mapa;

  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp2 >> temp;
    std::pair<int, int> par;
    if (mapa[temp2].first){
      mapa[temp2].first++;
    } else mapa[temp2] = {1, 0};
    if (temp >= 5) mapa[temp2].second++;
  }

  int num1 = mapa.size();
  
  int num2 = 0;
  for (auto i : mapa){
    if (i.second.first > num2) num2 = i.second.first;
  }
  
  int num3 = 0;
  for (auto i : mapa){
    if (i.second.first == num2) num3++;
  }
  
  int num4 = 0;
  for (auto i : mapa){
    if (i.second.first < i.second.second * 2) num4++; 
  }
  
  std::cout << num1 << std::endl;
  std::cout << num2 << " " << num3 << std::endl;
  std::cout << num4 << std::endl;
}