#include <bits/stdc++.h>
#define int long long
using pii = std::pair< int, int >;
const int N = 2e6 + 5;
int n, a[N], L[N], R[N], fa[N], dn[N], tot; std::vector< int > g[N];
struct node { int d1, d2; };
void upd(int x, int &d1, int &d2) {
  if (x <= 0) return;
  if (d2 < x) d2 = x;
  if (d1 < d2) std::swap(d1, d2);
} node dfs(int u, int p) {
  fa[u] = p, dn[u] = ++tot;
  int d1 = 0, d2 = 0;
  for (auto v : g[u]) if (v != p) {
    auto [vd1, vd2] = dfs(v, u);
    int tmp1 = L[v] - L[u], tmp2 = R[v] - R[u];
    upd(vd1 + std::max(tmp1, tmp2), d1, d2);
    upd(vd2 + std::min(tmp1, tmp2), d1, d2);
  }
  return {d1, d2};
}
signed main() {
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T; std::cin >> T; while (T--) {
    std::cin >> n; 
    for (int i = 1; i <= n; ++i) g[i].clear();
    for (int i = 1; i <= n; ++i) 
      std::cin >> a[i], L[i] = std::max(0ll, a[i]), R[i] = std::max(0ll, -a[i]);
    for (int i = 1, u, v; i < n; ++i) {
      std::cin >> u >> v;
      g[u].push_back(v), g[v].push_back(u);
    }
    auto [d1, d2] = dfs(1, 0);
    std::cout << std::abs(a[1]) + d1 + d2 << "\n";
  }
  return 0;
}