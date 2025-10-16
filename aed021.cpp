#include <iostream>
#include <algorithm>
#include <vector>

void clean_sort(std::string &frase){
  std::string frase2 = "";
  for (int i = 0; i < (int)frase.size(); i++){
    if (frase[i] != ' '){
      frase2 += tolower(frase[i]);
    }
  }
  std::sort(frase2.begin(), frase2.end(), [](char a, char b){return a < b;});
  frase = frase2;
}

int main(){
  int n;
  std::string temp;
  std::vector<std::string> nums = {};
  std::cin >> n;
  std::cin.ignore();

  for (int i = 0; i < n; i++){
    std::getline(std::cin, temp);
    clean_sort(temp);
    nums.push_back(temp);
  }

  std::sort(nums.begin(), nums.end());
  std::string atual = nums[0];
  int res = 0, count = 1;
  for (size_t i = 1; i < nums.size(); i++){
    if (atual == nums[i]){
      count++;
    } else {
      count = 1;
    }
    if (atual == nums[i] && count == 2){
      res++;
    }
    atual = nums[i];
  }
  std::cout << res << std::endl;
}
