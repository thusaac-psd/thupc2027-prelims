# include <bits/stdc++.h>

namespace kh {
  using namespace std;
  class dsu {
    vector<int> mo;
  public:
    dsu(int const n): mo(n + 1) { iota(mo.begin(), mo.end(), 0); }
    int find(int const x) { return mo[x] == x ? x : mo[x] = find(mo[x]); }
    bool merge(int x, int y) {
      if ((x = find(x)) == (y = find(y))) return false;
      else return mo[x] = y, true;
    }
  };
}

int main() {
  using namespace kh;
  constexpr static auto cmax = [] (auto& a, auto const& b)
  { return a < b ? a = b, true : false; };
  int n, m;
  cin >> n >> m;
  int W = 0;
  vector<tuple<int, int, int>> e(m);
  for (auto& [w, x, y]: e) cin >> x >> y >> w;
  int s, l;
  cin >> s >> l;
  vector<int> q(l);
  for (int& q: q) cin >> q;
  for (auto const& [w, x, y]: e) cmax(W, w);
  ++n, e.reserve(e.size() + q.size());
  for (int const q: q) e.emplace_back(W + 1, q, n);
  vector<vector<int>> oo(n + 1);
  vector<vector<int>> ii(n + 1);
  for (auto const& [w, x, y]: e) {
    oo[x].push_back(y);
    ii[y].push_back(x);
  }
  auto const vis = [n] (auto const& o, int const s) {
    vector<int> stk;
    stk.reserve(n);
    vector<bool> vis(n + 1);
    vis[s] = true, stk.push_back(s);
    while (!stk.empty()) {
      int const x = stk.back();
      stk.pop_back();
      for (int const y: o[x]) if (!vis[y])
        vis[y] = true, stk.push_back(y);
    }
    return vis;
  };
  auto const vs = vis(oo, s);
  auto const vn = vis(ii, n);
  dsu dsu(n);
  sort(e.begin(), e.end(), greater());
  long ans = 0;
  for (auto const& [w, x, y]: e) {
    if (!vs[x] || !vn[x]) continue;
    if (!vs[y] || !vn[y]) continue;
    if (!dsu.merge(x, y)) ans += w;
  }
  cout << ans << endl;
}
