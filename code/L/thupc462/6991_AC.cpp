#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define int long long
const int mod = 1e9 + 7;

void solve() {
  int n, k; cin >> n >> k;
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  vector<int> a(n + 1);
  for (int i = 1; i <= n; i++) cin >> a[i];
  int ans = 0;
  for (int i = 1; i <= n; i++) {
    bool flag = k < 0 && k % 2 == 0;
    vector<int> cnt(n + 1), vec(n + 1);
    auto dfs = [&](auto &&self, int u, int fa, int dep) -> int {
      vec[dep] = u;
      bool flag1 = (a[u] - a[i] == dep + k) && ((a[u] > a[i]) || (a[u] == a[i] && u > i));
      if (flag && flag1)
        ++cnt[vec[dep + (k >> 1) + 1]];
      int w = 1, sum = 0;
      for (int v : g[u]) if (v != fa) {
        int res = self(self, v, u, dep + 1);
        sum = (sum * (cnt[v] + 1) + w * res) % mod;
        (w *= (cnt[v] + 1)) %= mod;
      }
      if (flag) return (w - 1 + sum) % mod;
      if (!k && flag1) return (2 * sum + 1) % mod;
      return (sum + flag1) % mod;
    };
    int res = dfs(dfs, i, 0, 0);
    ans += res;
  }
  ans = (ans % mod + n + mod) % mod;
  cout << ans << endl;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  int T; cin >> T; while (T--) solve();
  return 0;
}