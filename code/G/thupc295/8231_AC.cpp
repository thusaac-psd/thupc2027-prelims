#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
typedef long long LL;
const int N = 3e5 + 5;

int n, m;
vector<int> g[N], rg[N];
vector<tuple<int, int, int>> e;

void fakemain() {
  cin >> n >> m, e.resize(m);
  rep (i, 1, n + 1) g[i].clear(), rg[i].clear();
  for (auto &[w, u, v] : e) {
    cin >> u >> v >> w;
    g[u].push_back(v), rg[v].push_back(u);
  }
  int s, l; 
  cin >> s >> l;
  rep (i, 1, l) {
    int x; cin >> x;
    rg[n + 1].push_back(x);
  }
  vector<char> v1(n + 2, 0), v2(n + 2, 0);
  queue<int> q; q.push(s), v1[s] = 1;
  for (int x; q.size(); ) {
    x = q.front(), q.pop();
    for (auto y : g[x]) if (!v1[y]) {
      v1[y] = 1, q.push(y);
    }
  }
  q.push(n + 1), v2[n + 1] = 1;
  for (int x; q.size(); ) {
    x = q.front(), q.pop();
    for (auto y : rg[x]) if (!v2[y]) {
      v2[y] = 1, q.push(y);
    }
  }
  vector<int> fa(n + 1, 0);
  rep (i, 1, n) fa[i] = i;
  for (auto x : rg[n + 1]) fa[x] = rg[n + 1].back();
  auto find = [&](int x) {
    auto dfs = [&](int x, auto &&self) -> int {
      return fa[x] == x ? x : fa[x] = self(fa[x], self);
    };
    return dfs(x, dfs);
  };
  sort(e.begin(), e.end()), reverse(e.begin(), e.end());
  LL sum = 0;
  for (auto [w, u, v] : e) if (v1[u] && v2[v]) {
    u = find(u), v = find(v);
    if (u == v) sum += w;
    else fa[u] = v;
  }
  cout << sum << '\n';
}

signed main() {
  cin.tie(0)->ios::sync_with_stdio(0), cout.tie(0);
  int T = 1;
  // cin >> T;
  while (T --) fakemain();
}