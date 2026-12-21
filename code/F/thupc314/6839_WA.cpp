#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

void solve() {
  int n;
  std::cin >> n;
  std::vector<i64> a(n);
  for (auto &i : a) std::cin >> i;

  i64 sum = std::accumulate(a.begin(), a.end(), 0ll);
  i64 min = *std::min_element(a.begin(), a.end());

  if (sum % min != 0) {
    std::cout << "No" << std::endl;
    return ;
  }
  sum /= min;
  int c2 = 0, c3 = 0;
  while (sum % 2 == 0) {
    sum /= 2;
    c2++;
  }
  while (sum % 3 == 0) {
    sum /= 3;
    c3++;
  }
  
  if (sum != 1) {
    std::cout << "No" << std::endl;
    return ;
  }

  std::vector b(c2 + 1, std::vector(c3 + 1, std::vector<int>{}));

  for (int i = 0; i < n; i++) {
    if (a[i] % min != 0) {
      std::cout << "No" << std::endl;
      return ;
    }
    a[i] /= min;
    int c2 = 0, c3 = 0;
    while (a[i] % 2 == 0) {
      a[i] /= 2;
      c2++;
    }
    while (a[i] % 3 == 0) {
      a[i] /= 3;
      c3++;
    }
    if (a[i] != 1) {
      std::cout << "No" << std::endl;
      return ;
    }
    b[c2][c3].emplace_back(i);
  }

  std::vector<std::vector<int>> op;

  auto from_left = [&](auto &&self, int i, int j, i64 need) -> bool {
    if (need == 0) return true;
    if (j == -1) return false;
    bool flag = true;
    if ((int)b[i][j].size() < need * 3) {
      flag = self(self, i, j - 1, need * 3 - b[i][j].size());
    }
    if (!flag) return false;
    for (int t = 0; t < need; t++) {
      int p1 = b[i][j].end()[-1];
      int p2 = b[i][j].end()[-2];
      int p3 = b[i][j].end()[-3];
      op.push_back({p1, p2, p3});
      b[i][j].erase(b[i][j].end() - 3, b[i][j].end());
      b[i][j + 1].emplace_back(std::min({p1, p2, p3}));
    }
    return true;
  };

  for (int i = 0; i < c2; i++) {

    for (int j = c3; j >= 0; j--) {
      if (b[i][j].size() == 0) continue;
      bool flag = from_left(from_left, i, j - 1, b[i][j].size() % 2);

      if (!flag) {
        std::cout << "No" << std::endl;
        return ;
      }

      assert(b[i][j].size() % 2 == 0);

      while (!b[i][j].empty()) {
        int p1 = b[i][j].end()[-1];
        int p2 = b[i][j].end()[-2];
        op.push_back({p1, p2});
        b[i][j].erase(b[i][j].end() - 2, b[i][j].end());
        b[i + 1][j].emplace_back(std::min({p1, p2}));
      }
    }
  }

  bool flag = from_left(from_left, c2, c3 - 1, 1 - b[c2][c3].size());
  if (!flag) {
    std::cout << "No" << std::endl;
    return ;
  }

  std::cout << "Yes" << std::endl;
  std::cout << op.size() << std::endl;
  for (auto v : op) {
    std::cout << v.size() << " ";
    for (auto i : v) std::cout << i + 1 << " ";
    std::cout << std::endl;
  }
}

int main() {
  int t;
  std::cin >> t;
  while (t--) solve();
}
