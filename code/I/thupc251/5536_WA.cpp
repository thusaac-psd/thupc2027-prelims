#include <algorithm>
#include <iostream>
#include <cstring>
#include <vector>

typedef long long i64;

struct pos { i64 x, y; } a[3], b[3];

inline void solve() {
  for(int i = 0; i < 3; ++i) std::cin >> a[i].x >> a[i].y;
  for(int i = 0; i < 3; ++i) std::cin >> b[i].x >> b[i].y;
  for(int i = 1; i < 3; ++i) a[i].x -= a[0].x, a[i].y -= a[0].y;
  for(int i = 1; i < 3; ++i) b[i].x -= a[0].x, b[i].y -= a[0].y;
  i64 D = a[1].x * a[2].y - a[2].x * a[1].y;

  int flag = 0;

  auto conform = [&](int k) {
    i64 x = a[1].x * b[k].y - a[1].y * b[k].x;
    i64 y = a[2].y * b[k].x - a[2].x * b[k].y;
    if(x % D != 0 || y % D != 0) flag = 1;
    else { b[k].x = x / D, b[k].y = y / D; }
  };

  conform(0), conform(1), conform(2);

  if(flag) {
    std::cout << "NO\n";
    return ;
  }
  
  for(int i = 0; i < 3; ++i) {
    for(int j = i+1; j < 3; ++j) {
      if(std::abs(b[i].x - b[j].x) > 1) flag = 1;
      if(std::abs(b[i].y - b[j].y) > 1) flag = 1;
      if(b[i].x == b[j].x && b[i].y == b[j].y) flag = 1;
    }
  }

  if(flag) {
    std::cout << "NO\n";
    return ;
  }

  for(int i = 0; i < 3; ++i) {
    int diff = b[i].y - b[i].x;
    if((diff % 3 + 3) % 3 != i) flag = 1;
  }

  if(flag) {
    std::cout << "NO\n";
    return ;
  }

  std::cout << "YES\n";
}

int main() {
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int t; std::cin >> t; while(t--) solve();
}