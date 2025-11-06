#include <iostream>
#include <vector>
#include <sstream>

int main(){
  int k = 0, n;
  std::string temp, temp2;
  std::vector<std::string> words;
  
  std::getline(std::cin, temp);
  std::stringstream ss(temp);

  while (ss >> temp2) k++;

  std::cin >> n;
  for (int i = 0; i < n; i++){
    std::cin >> temp2;
    words.push_back(temp2);
  }

  int index = 0;
  while (n != 1){
    index = (index + k - 1)%n;
    int index2 = index;
    auto pointer = words.begin();

    while (index--) pointer++;

    std::cout << words[index2] << std::endl;
    words.erase(pointer);
    index = index2;
    n--;
  }
  std::cout << words[0] << std::endl;
}