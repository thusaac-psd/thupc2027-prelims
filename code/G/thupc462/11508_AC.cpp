#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  int n, m; cin >> n >> m;
  vector<tuple<int, int, int>> edges(m);
  vector<vector<int>> g(n + 1), rg(n + 1);
  for (auto &[u, v, w] : edges) {
    cin >> u >> v >> w;
    g[u].push_back(v), rg[v].push_back(u);
  }

  int s, l; cin >> s >> l;
  vector<int> vec(l);
  for (auto &x : vec) cin >> x;
  vector<vector<int>> vis(2, vector<int>(n + 1));

  for (int flag : {0, 1}) {
    auto &adj = (!flag ? g : rg);
    vector<int> q = (flag ? vec : vector<int>{s});
    for (int u : q) vis[flag][u] = 1;

    for (int i = 0; i < q.size(); i++) {
      for (int v : adj[q[i]]) if (!vis[flag][v])
        vis[flag][v] = 1, q.push_back(v);
    }
  }

  vector<int> fa(n + 1);
  iota(fa.begin(), fa.end(), 0);
  auto find = [&](int u) {
    while (u != fa[u]) u = fa[u] = fa[fa[u]];
    return u;
  };
  auto merge = [&](int u, int v) {
    u = find(u), v = find(v);
    if (u == v) return false;
    return fa[u] = v, true;
  };

  for (int x : vec) merge(vec[0], x);
  sort(edges.begin(), edges.end(), [&](auto &a, auto &b) {
    return get<2>(a) > get<2>(b);
  });
  int ans = 0;
  for (auto [u, v, w] : edges) {
    if (!vis[0][u] || !vis[1][v]) continue;
    if (!merge(u, v)) ans += w;
  }
  cout << ans << endl;
  return 0;
}