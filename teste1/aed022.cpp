#include <iostream>
#include <algorithm>
#include <vector>

struct team{
  std::string name;
  int w, d, l , gs, ga;
  int diff = gs - ga;
  int points = w*3 + d;
};

bool custom(team a, team b){
  int points_a = a.points;
  int points_b = b.points;
  if (points_a > points_b){
    return true;
  } else if(points_a == points_b){
    int diff_a = a.diff;
    int diff_b = b.diff;
    if (diff_a > diff_b){
      return true;
    } else if(diff_a == diff_b) {
      return a.name < b.name;
    }
  }
  return false;
}

int main() {
  int n, w, d, l , gs, ga;
  std::string name;
  std::vector<team> times = {};
  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> name >> w >> d >> l >> gs >> ga;
    times.push_back({name, w, d, l , gs, ga});
  }
  std::sort(times.begin(), times.end(), custom);
  for (int i = 0; i < n; i++){
    std::cout << times[i].name << " " << times[i].points << " " << times[i].diff << std::endl;
  }
  
}