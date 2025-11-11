#include <iostream>
#include <vector>

int main(){
  int n, s, j, temp2;
  std::string line = "";
  char temp;

  std:: cin >> n >> s >> j;
  
  std::cin >> line;
  s--;
  int min = s;
  int max = s;
  for (int i = 0; i < j; i++){
    std::cin >> temp >> temp2;
    if (temp == 'L'){
      s -= temp2;
    } else {
      s += temp2;
    }
    max = (max >= s)? max : s;
    min = (min <= s)? min : s;
  }
  int res = 0;
  for (int i = min; i < max + 1; i++){
    res += line[i] == 'T';
  }
  std::cout << res << std::endl;
}