#include <iostream>
#include <queue>

struct process1{
  std::string name;
  size_t time;
};


int main(){
  size_t t, n, temp2;
  std::string temp1;
  std::queue<process1> processes;

  std::cin >> t >> n;

  for (size_t i = 0; i < n; i++){
    std::cin >> temp1 >> temp2;

    processes.push({temp1, temp2});
  }
  process1 atual;
  int iteration = 0;
  int time = 0;
  while (!processes.empty()){
    atual = processes.front();
    iteration++;
    if (atual.time > t){
      atual.time -= t;
      time += t;
      processes.push(atual);
      processes.pop();
    } else {
      processes.pop();
      time += atual.time;
      std::cout << atual.name << " " << time << " " << iteration << std::endl; 
    }
  }
  
  
}