// BLuemoon_
#include <bits/stdc++.h>

using namespace std;
using LL = long long;
using DB = double;

const int kMaxN = 2e3 + 5, kL = (1 << 24) + 5;
const LL kP = 998244353;

LL T = 1, n, k, a[kMaxN], d[kMaxN][kMaxN], ans, v[kMaxN][kMaxN], deg[kMaxN], dp[kL], f[kL], lg[kL], q[kMaxN], s[kMaxN];
vector<int> g[kMaxN];

void DFS(int u, int fa, int rt) {
  for (int v : g[u]) {
    v != fa && (d[rt][v] = d[rt][u] + 1, DFS(v, u, rt), 0);
  }
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  for (int i = 1; i < (1 << 23) + 2; i++) {
    lg[i << 1] = lg[i] + 1;
  }
  for (cin >> T; T; T--, ans = 0) {
    cin >> n >> k;
    for (int i = 1, u, v; i < n; i++) {
      cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
      DFS(i, 0, i);
    }
    for (int i = 1; i <= n; i++) {
      for (int j = 1; j <= n; j++) {
        if (i == j) {
          v[i][j] = 1;
        } else {
          v[i][j] = (abs(a[i] - a[j]) == d[i][j] + k), v[i][j] && (deg[i]++, deg[j]++);
        }
      }
    }
    for (int i = 1, k = 0; i <= n; i++, k = 0) {
      for (int j = 1; j <= n; j++) {
        v[i][j] && (deg[j] > deg[i] || deg[j] == deg[i] && j > i) && (q[k++] = j);
      }
      fill(s, s + k + 1, 0);
      for (int j = 0; j < k; j++) {
        for (int l = 0; l < k; l++) {
          !v[q[j]][q[l]] && (s[j] |= 1ll << l);
        }
      }
      int L = (1 << (k / 2)) - 1;
      for (int j = 0; j <= L; j++) {
        j && (f[j] = f[j ^ (1 << lg[j])] | s[lg[j]]), dp[j] = !(j & f[j]);
      }
      for (int j = 1; j <= L; j <<= 1) {
        for (int l = 0; l <= L; l++) {
          (j & l) && (dp[l] += dp[l ^ j]);
        }
      }
      for (int j = 0; j < 1 << (k - k / 2); j++) {
        j && (f[j] = f[j ^ (1 << lg[j])] | s[lg[j] + k / 2]), !(j & (f[j] >> (k / 2))) && ((ans += dp[L ^ (L & f[j])]) %= kP);
      }
    }
    cout << ans << '\n';
    for (int i = 1; i <= n; i++) {
      g[i].clear(), deg[i] = 0, fill(d[i], d[i] + n + 2, 0), fill(v[i], v[i] + n + 2, 0);
    }
  }
  return 0;
}