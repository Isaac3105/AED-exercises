#include <iostream>

int main(){
  int n, count, current, temp;
  current = -1;
  std::cin >> n;
  count = 0;
  for(int i = 0; i < n; i++){
    std::cin >> temp;
    if(temp%2 != 0){
      current = temp;
      count++;
    }
  }
  std::cout << count << " " << current << std::endl;
}