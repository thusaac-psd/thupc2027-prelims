#include <algorithm>
#include <iostream>
#include <cstring>
#include <vector>

inline void solve() {
  int n;
  std::cin >> n;
  if(n == 1) { std::cout << "0\n"; return ; }
  int m = (n+1)/2;
  std::cout << m << "\n";
  std::vector<std::pair<int, int>> rng;
  for(int i = 1; i <= (n+1)/2; ++i) rng.emplace_back(i, i-1+(n+1)/2);
  for(auto& [x, y]: rng) std::cout << x << ' ' << y << "\n";
  std::cout.flush();
  std::vector<int> a(m);
  int all0 = 1;
  for(int i = 0; i < m; ++i) {
    char c; std::cin >> c;
    a[i] = c == '1';
    if(c == '1') all0 = 0;
  }
  if(all0) { std::cout << rng[m-1].second+1 << "\n"; return ; }
  if(a[0]) {
    int last = 0;
    for(int i = 1; i < m; ++i) {
      if(a[i]) last = i;
    }
    std::cout << rng[last].first << "\n";
  }
  else {
    int first = 0;
    for(int i = m-1; ~i; --i) {
      if(a[i]) first = i;
    }
    std::cout << rng[first].second << "\n";
  }
}

int main() {
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  solve();
}