#include <iostream>
#include <vector>
#include <algorithm> 

int main(){
  int n, s, i, temp2, min, max, res;
  std::string temp;
  std::vector<char> tresu;
  std::cin >> n >> s >> i;
  min = s;
  max = s;
  s = s-1;
  std::cin >> temp;
  for (int j = 0; j < n; j++){
    tresu.push_back(temp[j]);
  }
  for (int j = 0; j < i; j++){
    std::cin >> temp >> temp2;
    if (temp == "R"){
      s += temp2;
    } else {
      s -= temp2;
    }
    if (s < min){
      min = s;
    }
    if (s > max) {
      max = s;
    }
  }
  res = std::count(tresu.begin() + min, tresu.begin() + max + 1, 'T');
  std::cout << res << std::endl;
  return 0;
}