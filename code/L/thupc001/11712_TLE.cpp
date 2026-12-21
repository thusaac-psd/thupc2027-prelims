# include <bits/stdc++.h>

int main() {
  using namespace std;
  constexpr int P = 1'000'000'007;
  auto const test = [] {
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> e(n - 1);
    vector<vector<int>> nn(n);
    for (auto& [u, v]: e) {
      cin >> u >> v;
      --u, --v;
      nn[u].push_back(v);
      nn[v].push_back(u);
    }
    vector<int> a(n);
    for (int& a: a) cin >> a;
    vector<int> pow2(n + 1, 1);
    vector<int> inv(n + 1, 1);
    for (int i = 1; i <= n; ++i)
      pow2[i] = 2 * pow2[i - 1] % P;
    for (int i = 2; i <= n; ++i)
      inv[i] = 1l * (P - P / i) * inv[P % i] % P;
    auto dis(vector(n, vector(n, -1)));
    auto const init_dep = [&] (int const g, int const m) {
      vector<int> dep(n, -2);
      function<void(int, int, int)> se = [&] (int const g, int const m, int const x) {
        dep[g] = x;
        for (int const d: nn[g]) if (d != m) se(d, g, x + 1);
      };
      se(g, m, 0);
      return dep;
    };
    for (int i = 0; i != n; ++i) dis[i] = init_dep(i, -1);
    auto w(vector(n, vector(n, vector<int>())));
    auto const init_w = [&] (int const g, int const m) {
      if (k >= 0) return vector<int>();
      auto const dep = init_dep(g, m);
      vector<int> w;
      for (int i = 0; i != n; ++i)
        if (2 * (dep[i] + 1) == -k)
          w.push_back(i);
      return w;
    };
    for (auto const& [u, v]: e) {
      w[u][v] = init_w(u, v);
      w[v][u] = init_w(v, u);
    }
    vector<unordered_map<int, int>> f(n);
    vector<unordered_map<int, int>> g(n);
    int ans = 0;
    function<void(int, int, int)> se0 =
      [&] (int const x, int const m, int const dep) {
        for (int const d: nn[x]) if (d != m) se0(d, x, dep + 1);
        // cerr << "se0" << ' ' << x << endl;
        ans = (ans + 1) % P;
        // cerr << __LINE__ << ' ' << ans << endl;
        for (int const d: nn[x]) if (d != m) {
          ans = (ans + f[d][a[x] + dep]) % P;
          ans = (ans + g[d][a[x] - dep]) % P;
        }
        // cerr << __LINE__ << ' ' << ans << endl;
        for (int const s: nn[x]) if (s != m) {
          for (int const t: nn[x]) if (t != m) {
            if (s == t) continue;
            int const u = f[s][a[x] + dep];
            int const v = g[t][a[x] - dep];
            ans = (ans + 1l * u * v) % P;
          }
        }
        // cerr << __LINE__ << ' ' << ans << endl;
        for (int const s: nn[x]) if (s != m)
          for (int const t: nn[x]) if (t != m)
            if (s != t)
              for (auto const& [ks, vs]: f[s])
                for (auto const& [kt, vt]: g[t])
                  if (ks - kt == 2 * dep)
                    ans = (ans + 1l * vs * vt) % P;
        // cerr << __LINE__ << ' ' << ans << endl;
        for (int const d: nn[x]) if (d != m) {
          if (f[d].size() > f[x].size()) f[x].swap(f[d]);
          if (g[d].size() > g[x].size()) g[x].swap(g[d]);
          for (auto const& [k, v]: f[d]) f[x][k] = (f[x][k] + v) % P;
          for (auto const& [k, v]: g[d]) g[x][k] = (g[x][k] + v) % P;
          unordered_map<int, int>().swap(f[d]);
          unordered_map<int, int>().swap(g[d]);
        }
        f[x][a[x] + dep] = (2 * f[x][a[x] + dep] + 1) % P;
        g[x][a[x] - dep] = (2 * g[x][a[x] - dep] + 1) % P;
      };
    function<void(int, int, int)> se1 =
      [&] (int const x, int const m, int const dep) {
        for (int const d: nn[x]) if (d != m) se1(d, x, dep + 1);
        // cerr << "se1" << ' ' << x << endl;
        ans = (ans + 1) % P;
        // cerr << __LINE__ << ' ' << ans << endl;
        vector<unordered_map<int, int>> aa(n);
        unordered_map<int, int> all;
        if (m >= 0)
          for (int const y: w[m][x])
            ++aa[x][a[y]];
        for (int const d: nn[x]) if (d != m)
          for (int const y: w[d][x])
            ++aa[d][a[y]];
        for (int i = 0; i != n; ++i) {
          for (auto const& [k, v]: aa[i]) {
            auto const it = all.emplace(k, 1).first;
            it->second = (1l * it->second * (v + 1)) % P;
          }
        }
        // for (auto const& [k, v]: all)
        // cerr << "all" << ' ' << k << ' ' << v << endl;
        for (auto const& [k, v]: all)
          ans = (ans + v - 1l + P) % P;
        for (int i = 0; i != n; ++i)
          for (auto const& [k, v]: aa[i])
            ans = (ans - v + P) % P;
        // cerr << __LINE__ << ' ' << ans << endl;
        for (int const d: nn[x]) if (d != m) {
          for (auto const& [k, v]: all) {
            ans = (ans + (1l * v * inv[aa[d][k] + 1] - 1) % P * f[d][k + dep]) % P;
            ans = (ans + (1l * v * inv[aa[d][k] + 1] - 1) % P * g[d][k - dep]) % P;
          }
        }
        // cerr << __LINE__ << ' ' << ans << endl;
        unordered_map<int, int> vv;
        for (int const s: nn[x]) if (s != m) {
          for (int const t: nn[x]) if (t != m) {
            if (s == t) continue;
            for (auto const& [ks, vs]: f[s]) {
              for (auto const& [kt, vt]: g[t]) {
                if (ks - kt == 2 * dep) {
                  int const k = (ks + kt) / 2;
                  all.emplace(k, 1);
                  int const vx = 1l * inv[aa[s][k] + 1] * inv[aa[t][k] + 1] % P * all[k] % P;
                  ans = (ans + 1l * vs * vt % P * vx) % P;
                }
              }
            }
          }
        }
        // cerr << __LINE__ << ' ' << ans << endl;
        for (auto const& [k, v]: all) {
          f[x][k + dep] = (f[x][k + dep] + 1l * v * inv[aa[x][k] + 1] - 1) % P;
          g[x][k - dep] = (g[x][k - dep] + 1l * v * inv[aa[x][k] + 1] - 1) % P;
        }
        for (int const d: nn[x]) if (d != m) {
          for (auto const& [k, v]: f[d]) {
            int const id = inv[aa[d][k - dep] + 1];
            int const ix = inv[aa[x][k - dep] + 1];
            all.emplace(k - dep, 1);
            f[x][k] = (f[x][k] + 1l * id * ix % P * all[k - dep] % P * v) % P;
          }
          for (auto const& [k, v]: g[d]) {
            int const id = inv[aa[d][k + dep] + 1];
            int const ix = inv[aa[x][k + dep] + 1];
            all.emplace(k + dep, 1);
            g[x][k] = (g[x][k] + 1l * id * ix % P * all[k + dep] % P * v) % P;
          }
          unordered_map<int, int>().swap(f[d]);
          unordered_map<int, int>().swap(g[d]);
        }
        // for (auto const& [k, v]: f[x]) if (v)
        // fprintf(stderr, "f[%i][%i] = %i\n", x, k, v);
        // for (auto const& [k, v]: g[x]) if (v)
        // fprintf(stderr, "g[%i][%i] = %i\n", x, k, v);
      };
    if (k > 0 || k & 1) {
      ans += n;
      for (int i = 0; i != n; ++i)
        for (int j = 0; j != i; ++j)
          ans += dis[i][j] + k == abs(a[i] - a[j]);
    }
    if (k == 0)
      se0(0, -1, 0);
    if (k < 0 && !(k & 1))
      se1(0, -1, 0);
    cout << (ans + P) % P << '\n';
  };
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  for (int i = 1; i <= t; ++i) test();
}
