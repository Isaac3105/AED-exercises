#include <iostream>
#include <algorithm>
#include <set>
#include <vector>

std::string normalize(const std::string &a) {
  std::string copy = "";
  for (int i = 0; i < (int) a.size(); i++){
    if (a[i] != ' ' && a[i] != '\n'){
      copy += std::tolower(a[i]);
    }
  }
  std::sort(copy.begin(), copy.end());
  return copy;
}

int main() {
  int n;
  std::string temp;
  std::vector<std::string> frases = {};

  std::cin >> n;
  std::cin.ignore();
  for (int i = 0; i < n; i++){
    std::getline(std::cin, temp);
    frases.push_back(normalize(temp));
  }
  std::sort(frases.begin(), frases.end());
  int res = 0;
  std::string atual = frases[0];
  int num = 1;
  for (int i = 1; i < n; i++){
    if (num == 1 && atual == frases[i]){
      res++;
      num++;
    }
    if (atual != frases[i]){
      num = 1;
      atual = frases[i];
    }
  }
  

  std::cout << res << std::endl;
}

