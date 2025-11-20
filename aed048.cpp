#include <iostream>
#include <set>

int main(){
  auto custom = [] (int a, int b) {return a<=b;};
  int a, b, temp;
  std::multiset<int, decltype(custom)> energies_b(custom);
  std::multiset<int, decltype(custom)> energies_a(custom);
  std::cin >> a;

  for (int i = 0; i < a; i++){
    std::cin >> temp;
    energies_a.insert(temp);
  }
  std::cin >> b;

  for (int i = 0; i < b; i++){
    std::cin >> temp;
    energies_b.insert(temp);
  }

  while (energies_a.size() && energies_b.size()){
    int poke_a = *energies_a.rbegin();
    int poke_b = *energies_b.rbegin();

    energies_a.erase(std::prev(energies_a.end()));
    energies_b.erase(std::prev(energies_b.end()));
    
    if (poke_a > poke_b){
      energies_a.insert(poke_a - poke_b);
    } else if(poke_a < poke_b){
      energies_b.insert(poke_b - poke_a);
    }
  }

  if (energies_a.size()){
    std::cout << "Alice wins" << std::endl;
    std::cout << energies_a.size() << std::endl;
  } else if(energies_b.size()) {
    std::cout << "Bob wins" << std::endl;
    std::cout << energies_b.size() << std::endl;
  } else {
    std::cout << "Tie" << std::endl;
    std::cout << 0 << std::endl;
  }
}