#include <bits/stdc++.h>
using namespace std;

#define vec vector
#define int long long

const int inf64 = 0x3f3f3f3f3f3f3f3f;

void solve() {
  int n;
  cin >> n;
  vec<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vec<vec<int>> adj(n + 1);
  for (int i = 1; i < n; ++i) {
    int u, v; cin >> u >> v;
    adj[u].emplace_back(v);
    adj[v].emplace_back(u);
  }

  vec<array<int, 8>> dp(n + 1);
  auto DFS = [&](auto &self, int u, int fs) -> void {
    dp[u].fill(-inf64);
    for (int i = -1; i < 2; ++i)
      dp[u][(1 << (i + 1))] = a[u] * i;
    for (int v : adj[u]) if (v != fs) {
      self(self, v, u);
      array<int, 8> ndp{};
      ndp.fill(-inf64);
      for (int x = 0; x < 8; ++x)
        for (int y = 0; y < 8; ++y) {
          if ((x & 1) && (y & 1)) continue;
          if ((x & 4) && (y & 4)) continue;
          int t = 0;
          for (int i = -1; i < 2; ++i)
            for (int j = -1; j < 2; ++j)
              if ((x & (1 << (i + 1))) && (y & (1 << (j + 1))))
                t |= 1 << (i + j + 1);
          ndp[t] = max(ndp[t], dp[u][x] + dp[v][y]);
        }
      dp[u] = ndp;
    }
    array<int, 8> ndp{};
    ndp.fill(-inf64);
    for (int x = 0; x < 8; ++x)
      ndp[x | 2] = max(ndp[x | 2], dp[u][x]);
    dp[u] = ndp;
  };
  DFS(DFS, 1, 0);

  // if (n == 3) {
  //   cerr << dp[2][3] << endl;
  // }

  auto ans = *max_element(dp[1].begin(), dp[1].end());
  cout << ans << "\n";
}

signed main() {
  ios::sync_with_stdio(false), cin.tie(nullptr);

  int t;
  cin >> t;
  for (int cas = 1; cas <= t; ++cas) {
    solve();
  }

  cout.flush();
  return 0;
}
