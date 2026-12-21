#include <bits/stdc++.h>

using namespace std;
using LL = long long;

const int kMaxN = 2e6 + 5;
const LL kInf = 1e18;

LL a[kMaxN], f[kMaxN][3], F[3], n, t;
vector<int> g[kMaxN];

void Dfs(int u, int fa) {
  f[u][1] = 0, f[u][0] = -a[u], f[u][2] = a[u];
  for (int v : g[u]) {
    if (v != fa) {
      Dfs(v, u);
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          int _i = i - 1, _j = j - 1;
          int nxt = _i + max(0, _j);
          if (-1 <= nxt && nxt <= 1) {
            F[nxt + 1] = max(F[nxt + 1], f[u][i] + f[v][j]);
          }
        }
      }
      for (int i = 0; i < 3; i++) {
        f[u][i] = F[i], F[i] = -kInf;
      }
    }
  }
}

void Calc() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }
  for (int i = 1, u, v; i < n; i++) {
    cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  for (int i = 0; i < 3; i++) {
    F[i] = -kInf;
  }
  Dfs(1, 0);
  cout << max({f[1][0], f[1][1], f[1][2]}) << "\n";
}

void Init() {
  for (int i = 1; i <= n; i++) {
    g[i].clear();
  }
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  for (cin >> t; t; t--) {
    Calc();
    Init();
  }
  return 0;
}