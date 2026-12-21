#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

constexpr int N = 60, M = 38;

void solve() {
  int n;
  std::cin >> n;

  i64 sum = 0;
  std::vector<i64> a(n);
  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
    sum += a[i];
  }

  int x = 0, y = 0;
  while (sum % 2 == 0) {
    sum /= 2;
    x++;
  }
  while (sum % 3 == 0) {
    sum /= 3;
    y++;
  }
  for (int i = 0; i < n; i++) {
    if (a[i] % sum != 0) {
      std::cout << "No\n";
      return;
    }
  }

  std::vector h(N, std::vector<std::vector<int>>(M));
  std::vector<std::vector<int>> f(N);
  std::vector<int> b(n), c(n);
  for (int i = 0; i < n; i++) {
    a[i] /= sum;
    while (a[i] % 2 == 0) {
      b[i]++;
      a[i] /= 2;
    }
    while (a[i] % 3 == 0) {
      c[i]++;
      a[i] /= 3;
    }
    f[b[i]].push_back(c[i]);
    h[b[i]][c[i]].push_back(i);
  }
  for (int i = 0; i < N; i++) {
    std::sort(f[i].begin(), f[i].end());
  }
  
  int cnt = 0;
  std::vector<std::array<int, 2>> que;
  que.push_back({x, y});
  std::vector g(N, std::vector<int>(M));
  while (!que.empty()) {
    auto [x, y] = que.back();
    que.pop_back();
    if (x < 0 || y < 0) {
      std::cout << "No\n";
      return;
    }
    if (!f[x].empty()) {
      int z = f[x].back();
      if (z != y) {
        g[x][y - 1]++;
        que.push_back({x, y - 1});
        que.push_back({x, y - 1});
        que.push_back({x, y - 1});
      } else {
        cnt++;
        f[x].pop_back();
      }
    } else {
      std::vector<std::array<int, 2>> nque;
      while (!que.empty()) {
        auto [x, y] = que.back();
        que.pop_back();
        nque.push_back({x - 1, y});
        nque.push_back({x - 1, y});
      }
      nque.push_back({x - 1, y});
      nque.push_back({x - 1, y});
      que = nque;
    }
    if (cnt + que.size() > n) {
      std::cout << "No\n";
      return;
    }
  }
  if (cnt == n) {
    std::cout << "Yes\n";
    std::vector<std::vector<int>> ans;
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < M; j++) {
        auto &w = h[i][j];
        int len = w.size();
        std::sort(w.begin(), w.end());
        if (len > 1) {
          for (int k = 0; k < g[i][j]; k++) {
            ans.push_back({w[k * 3], w[k * 3 + 1], w[k * 3 + 2]});
            h[i][j + 1].push_back(w[k * 3]);
          }
          for (int k = 3 * g[i][j]; k < len; k += 2) {
            ans.push_back({w[k], w[k + 1]});
            h[i + 1][j].push_back(w[k]);
          }
        }
      }
    }
    std::cout << ans.size() << "\n";
    for (auto t : ans) {
      std::cout << t.size() << " ";
      for (auto i : t) {
        std::cout << i + 1 << " ";
      }
      std::cout << "\n";
    }
  } else {
    std::cout << "No\n";
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}