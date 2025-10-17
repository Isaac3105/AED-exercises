#include <iostream>
#include <vector>
#include <algorithm>

struct team{
  std::string name;
  int wins, draws, losses, goals_s, goals_a;
};

bool sort_team(team time, team time2){
  int points1 = time.wins*3 + time.draws; 
  int points2 = time2.wins*3 + time2.draws; 
  int gols1 = time.goals_s - time.goals_a; 
  int gols2 = time2.goals_s - time2.goals_a; 
  if (points1 == points2){
    if (gols1 == gols2){
      return time.name < time2.name;
    }
    return gols1 > gols2;
  }
  return points1 > points2;
}

int main(){
  int n, wins, draws, losses, goals_s, goals_a;
  std::string name;
  std::vector<team> teams = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> name >> wins >> draws >> losses >> goals_s >> goals_a;
    teams.push_back({name, wins, draws, losses, goals_s, goals_a});
  }
  
  std::sort(teams.begin(), teams.end(), sort_team);

  for (size_t i = 0; i < teams.size(); i++){
    std::cout << teams[i].name << " " << teams[i].wins*3 + teams[i].draws << " " << teams[i].goals_s - teams[i].goals_a << std::endl;
  }
  
}