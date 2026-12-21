#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;

#define ALL(x) begin(x), end(x)
#define SZ(x) (int)(x).size()

const int kN = 2e6 + 10;
int n, a[kN];
vi adj[kN];

ll f[kN], ans;

void Dfs(int u, int fa) {
  f[u] = abs(a[u]);
  ans = max(ans, 2ll * abs(a[u]));
  for (int v : adj[u]) {
    if (v == fa) continue;
    Dfs(v, u);
    ans = max(ans, f[u] + f[v] + abs(a[u] - a[v]));
    f[u] = max(f[u], f[v] + abs(a[u] - a[v]));
  }
}

void Solve() {
  cin >> n;
  for (int i = 1; i <= n; i++) cin >> a[i];

  for (int i = 1; i <= n; i++) adj[i].clear();
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v), adj[v].push_back(u);
  }

  ans = 0;
  Dfs(1, 0);
  cout << ans / 2 << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;
  while (T--) Solve();
}