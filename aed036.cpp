#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

struct point{
  int x;
  int y;
};

bool operator==(point a, point b){
  return a.x == b.x && a.y == b.y;
}

bool operator!=(point a, point b){
  return !(a==b);
}

long long cross(point O, point A, point B){
  return (long long)(A.x - O.x) * (B.y - O.y) - (long long)(A.y - O.y) * (B.x - O.x);
}

int main(){
  int n, temp1, temp2;
  std::vector<point> points;
  std::vector<point> res;

  std::cin >> n;

  for (int i = 0; i < n; i++){
    std::cin >> temp1 >> temp2;
    points.push_back({temp1, temp2});
  }

  std::sort(points.begin(), points.end(), [](point a, point b){
    return (a.x < b.x) || (a.x == b.x && a.y < b.y);
  });

  for (int i = 0; i < n; i++){
    while (res.size() >= 2 && cross(res[res.size()-2], res[res.size()-1], points[i]) <= 0){
      res.pop_back();
    }
    res.push_back(points[i]);
  }

  size_t lower_size = res.size();
  for (int i = n - 2; i >= 0; i--){
    while (res.size() > lower_size && cross(res[res.size()-2], res[res.size()-1], points[i]) <= 0){
      res.pop_back();
    }
    res.push_back(points[i]);
  }

  res.pop_back();

  int start_idx = 0;
  for (size_t i = 1; i < res.size(); i++){
    if (res[i].y < res[start_idx].y || 
        (res[i].y == res[start_idx].y && res[i].x < res[start_idx].x)){
      start_idx = i;
    }
  }

  std::vector<point> ordered;
  for (size_t i = 0; i < res.size(); i++){
    ordered.push_back(res[(start_idx + i) % res.size()]);
  }

  std::cout << res.size() << std::endl;
  for (const auto& p : ordered){
    std::cout << p.x << " " << p.y << std::endl;
  }
}
