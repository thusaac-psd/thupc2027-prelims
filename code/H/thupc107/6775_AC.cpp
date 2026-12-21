#include <bits/stdc++.h>

using namespace std;
using LL = long long;

const int kMaxN = 2e6 + 5;
const LL kInf = 1e18;

LL a[kMaxN], f[kMaxN][3][3], F[3][3], n, t;
vector<int> g[kMaxN];

void Dfs(int u, int fa) {
  f[u][1][1] = 0, f[u][0][0] = -a[u], f[u][2][2] = a[u];
  for (int v : g[u]) {
    if (v != fa) {
      Dfs(v, u);
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          for (int _i = 0; _i < 3; _i++) {
            int x = i - 1 + max(0, _i - 1);
            if (-1 <= x && x <= 1) {
              for (int _j = 0; _j < 3; _j++) {
                int y = j - 1 + min(0, _j - 1);
                if (-1 <= y && y <= 1) {
                  F[x + 1][y + 1] = max(F[x + 1][y + 1], f[u][i][j] + f[v][_i][_j]);
                }
              }
            }
          }
        }
      }
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          f[u][i][j] = F[i][j], F[i][j] = -kInf;
        }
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
    for (int j = 0; j < 3; j++) {
      F[i][j] = -kInf;
    }
  }
  for (int i = 1; i <= n; i++) {
    for (int j = 0; j < 3; j++) {
      for (int k = 0; k < 3; k++) {
        f[i][j][k] = -kInf;
      }
    }
  }
  Dfs(1, 0);
  LL ans = -kInf;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ans = max(ans, f[1][i][j]);
    }
  }
  cout << ans << "\n";
}

void Init() {
  for (int i = 1; i <= n; i++) {
    g[i].clear();
    for (int j = 0; j < 3; j++) {
      for (int k = 0; k < 3; k++) {
        f[i][j][k] = -kInf;
      }
    }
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