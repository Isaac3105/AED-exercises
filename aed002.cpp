#include <iostream>
#include <vector>

int main(){
  int n, x;

  std::cin >> n >> x;

  std::vector<int> arr = {};

  for(int i = 0; i < n; i++){
    int temp;
    std::cin >> temp;
    if(temp != x){
      arr.push_back(temp);
    }
  }
  std::cout << arr.size() << std::endl;
  std::cout << arr[0];
  for (size_t i = 1; i < arr.size(); i++){
    std::cout << " " << arr[i];
  }
  std::cout << std::endl;
  
}