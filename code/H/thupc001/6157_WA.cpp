# include <bits/stdc++.h>

int main() {
  using namespace std;
  constexpr static auto cmax = [] (auto& a, auto const& b)
  { return a < b ? a = b, true : false; };
  constexpr static auto cmin = [] (auto& a, auto const& b)
  { return b < a ? a = b, true : false; };
  auto const test = [] {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& a: a) cin >> a;
    vector<pair<int, int>> e(n - 1);
    vector<vector<int>> nn(n);
    for (auto& [u, v]: e) {
      cin >> u >> v;
      --u, --v;
      nn[u].push_back(v);
      nn[v].push_back(u);
    }
    vector<long> pos(n);
    vector<long> neg(n);
    function<void(int, int)> up = [&] (int const g, int const m) {
      for (int const d: nn[g]) {
        if (d == m) continue;
        up(d, g);
        cmax(pos[g], pos[d]);
        cmax(neg[g], neg[d]);
      }
      int const b = m >= 0 ? a[g] - a[m] : a[g];
      if (b > 0) pos[g] += +b;
      if (b < 0) neg[g] += -b;
    };
    function<long(int, int, long, long)> dn =
      [&] (int const g, int const m, long po, long no) {
        vector<long> p(1, po);
        vector<long> n(1, no);
        for (int const d: nn[g]) {
          if (d == m) continue;
          p.push_back(pos[d]);
          n.push_back(neg[d]);
        }
        nth_element(p.begin(), next(p.begin()), p.end(), greater());
        nth_element(n.begin(), next(n.begin()), n.end(), greater());
        long ans = LONG_MAX;
        for (int const d: nn[g]) {
          if (d == m) continue;
          long const pm = p[pos[d] == p.front()];
          long const nm = n[neg[d] == n.front()];
          long const pg = max(a[g] - a[d], 0);
          long const ng = max(a[d] - a[g], 0);
          cmin(ans, dn(d, g, pm + pg, nm + ng));
        }
        for (int const d: nn[g]) {
          if (d == m) continue;
          int const pp = max({ +a[g], +a[d], 0 });
          int const nn = max({ -a[g], -a[d], 0 });
          long pr = p[pos[d] == p.front()];
          long nr = n[neg[d] == n.front()];
          pr -= min(pr, long(nn));
          nr -= min(nr, long(pp));
          long pd = pos[d] - max(a[d] - a[g], 0);
          long nd = neg[d] - max(a[g] - a[d], 0);
          pd -= min(pd, long(nn));
          nd -= min(nd, long(pp));
# if 0
          fprintf(stderr,
              "info edge (%i, %i):\n"
              "  %i: (+) %li (-) %li\n"
              "  %i: (+) %li (-) %li\n"
              "  edge: %i - %i\n",
              g, d,
              g, pr, nr,
              d, pd, nd,
              pp, nn);
# endif
          cmin(ans, pp + nn + 2 * max({ pr, nr, pd, nd }));
        }
        long pr = p.front();
        long nr = n.front();
        pr -= min(pr, long(max(-a[g], 0)));
        nr -= min(nr, long(max(+a[g], 0)));
        cmin(ans, abs(a[g]) + 2 * max(pr, nr));
        return ans;
      };
    cout << (up(0, -1), dn(0, -1, 0, 0)) << '\n';
  };
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  for (int i = 1; i <= t; ++i) test();
}
