#include <iostream>
#include <map>

int main(){
  int n, temp2;
  std::string temp;
  std::map<std::string, std::pair<int,int>> mapa;
  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp >> temp2;
    if(mapa[temp].first){
      mapa[temp].first++;
    } else mapa[temp] = {1, 0}; 
    if(temp2 >= 5) mapa[temp].second++;
  }

  int max = 0;
  int count = 0;
  int ab_av = 0;
  for (auto i : mapa){
    if (i.second.first > max){
      max = i.second.first;
      count = 1;
    } else if(i.second.first == max) count++;

    if(i.second.first < i.second.second*2) ab_av++;
  }
  std::cout << mapa.size() << std::endl;
  std::cout << max << " " << count << std::endl;
  std::cout << ab_av << std::endl;
}
