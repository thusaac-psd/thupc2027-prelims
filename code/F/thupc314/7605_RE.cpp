#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

bool check_solution(std::vector<i64> a, const std::vector<std::vector<int>> &op) {
  for (auto v : op) {
    if (v.size() == 2) {
      int x = v[0];
      int y = v[1];
      if (a[x] < 0 || a[y] < 0) return false;
      if (a[x] != a[y]) return false;
      i64 d = a[x] * 2;
      a[x] = -1;
      a[y] = -1;
      a[std::min({x, y})] = d;
    } else if (v.size() == 3) {
      int x = v[0];
      int y = v[1];
      int z = v[2];
      if (a[x] < 0 || a[y] < 0 || a[z] < 0) return false;
      if (a[x] != a[y] || a[y] != a[z]) return false;
      i64 d = a[x] * 3;
      a[x] = -1;
      a[y] = -1;
      a[z] = -1;
      a[std::min({x, y, z})] = d;
    } else {
      return false;
    }
  }

  return *std::max_element(a.begin() + 1, a.end()) == -1;
}

void solve() {
  int n;
  std::cin >> n;
  std::vector<i64> a(n);
  for (auto &i : a) std::cin >> i;

  i64 sum = std::accumulate(a.begin(), a.end(), 0ll);
  i64 gcd = a[0];
  for (int i = 0; i < n; i++) gcd = std::gcd(gcd, a[i]);

  if (sum % gcd != 0) {
    std::cout << "No" << std::endl;
    assert(false);
    return ;
  }
  sum /= gcd;
  int C2 = 0, C3 = 0;
  while (sum % 2 == 0) {
    sum /= 2;
    C2++;
  }
  while (sum % 3 == 0) {
    sum /= 3;
    C3++;
  }
  
  if (sum != 1) {
    std::cout << "No" << std::endl;
    assert(false);

    return ;
  }

  std::vector b(C2 + 1, std::vector(C3 + 1, std::vector<int>{}));

  for (int i = 0; i < n; i++) {
    if (a[i] % gcd != 0) {
      std::cout << "No" << std::endl;
      assert(false);
      return ;
    }
    i64 x = a[i] / gcd;
    int c2 = 0, c3 = 0;
    while (x % 2 == 0) {
      x /= 2;
      c2++;
    }
    while (x % 3 == 0) {
      x /= 3;
      c3++;
    }
    if (x != 1) {
      std::cout << "No" << std::endl;
    assert(false);
      return ;
    }
    if (c2 > C2 || c3 > C3) {
      std::cout << "No" << std::endl;
    assert(false);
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

  for (int i = 0; i < C2; i++) {

    for (int j = C3; j >= 0; j--) {
      if (b[i][j].size() == 0) continue;
      bool flag = from_left(from_left, i, j - 1, b[i][j].size() % 2);

      if (!flag) {
        std::cout << "No" << std::endl;
    assert(false);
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

  bool flag = from_left(from_left, C2, C3 - 1, 1 - b[C2][C3].size());
  if (!flag) {
    std::cout << "No" << std::endl;
    assert(false);
    return ;
  }

  assert(check_solution(a, op));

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
