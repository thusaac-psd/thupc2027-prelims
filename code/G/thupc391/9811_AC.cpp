#include <bits/stdc++.h>
using namespace std;

#define vec vector
#define int long long

signed main() {
  ios::sync_with_stdio(false), cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vec<vec<int>> nxt(n + 1), pre(n + 1);
  vec<tuple<int, int, int>> edges;
  for (int i = 1; i <= m; ++i) {
    int u, v, w;
    cin >> u >> v >> w;
    nxt[u].emplace_back(v);
    pre[v].emplace_back(u);
    edges.emplace_back(u, v, w);
  }
  int s, l;
  cin >> s >> l;
  vec<int> Q(l);
  for (int &x : Q) cin >> x;

  vec<int> vis1(n + 1), vis2(n + 1);
  auto DFS1 = [&](auto &self, int u) -> void {
    vis1[u] = 1;
    for (int v : nxt[u]) if (!vis1[v]) self(self, v);
  };
  auto DFS2 = [&](auto &self, int u) -> void {
    vis2[u] = 1;
    for (int v : pre[u]) if (!vis2[v]) self(self, v);
  };
  DFS1(DFS1, s);
  for (int x : Q) if (!vis2[x]) DFS2(DFS2, x);

  vec<int> vld(n + 1);
  for (int i = 1; i <= n; ++i) vld[i] = vis1[i] & vis2[i];

  // for (int x : vis1) cerr << x << " ";
  // cerr << endl;
  // for (int x : vis2) cerr << x << " ";
  // cerr << endl;

  vec<tuple<int, int, int>> e;
  vec<int> dsu(n + 1);
  iota(dsu.begin() + 1, dsu.end(), 1);
  auto find = [&](int x) -> int {
    while (x ^ dsu[x]) x = dsu[x] = dsu[dsu[x]];
    return x;
  };
  int ans = 0;
  for (auto [u, v, w] : edges) {
    if (vld[u] && vld[v]) {
      ans += w;
      e.emplace_back(w, u, v);
      // cerr << u << " " << v << " " << w << endl;
    }
  }
  // for (int i = 0; i + 1 < Q.size(); ++i) e.emplace_back(0, Q[i], Q[i + 1]);
  for (int i = 0; i + 1 < Q.size(); ++i) dsu[find(Q[i])] = find(Q[i + 1]);
  sort(e.begin(), e.end(), greater<tuple<int, int, int>>());
  for (auto [w, u, v] : e) {
    if (find(u) == find(v)) continue;
    ans -= w;
    dsu[find(u)] = find(v);
  }

  cout << ans << "\n";

  cout.flush();
  return 0;
}
