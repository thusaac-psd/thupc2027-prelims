#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
constexpr int N = 2e6 + 5;
constexpr ll inf = 1e18;
constexpr int B = 2;
int n, a[N];
ll f[N], g[N][2];
vector<int> G[N];

void dfs(int u, int fa) {
  ll gu0[B];
  ll gu1[B];
  for (int i = 0; i < B; ++i) {
    gu0[i] = gu1[i] = 0;
  }

  f[u] = 0;
  for (int v : G[u]) {
    if (v == fa) continue;
    dfs(v, u);
    f[u] += f[v];

    ll cur = g[v][0];
    for (int i = 0; i < B; ++i) {
      if (cur > gu0[i]) {
        swap(gu0[i], cur);
      }
    }

    cur = g[v][1];
    for (int i = 0; i < B; ++i) {
      if (cur > gu1[i]) {
        swap(gu1[i], cur);
      }
    }
    // if (g[v][0] > gu0) {
    //   su0 = gu0;
    //   gu0 = g[v][0];
    // } else if (g[v][0] > su0) {
    //   su0 = g[v][0];
    // }

    // if (g[v][1] > gu1) {
    //   su1 = gu1;
    //   gu1 = g[v][1];
    // } else if (g[v][1] > su1) {
    //   su1 = g[v][1];
    // }
    // gu0 = max(gu0, g[v][0]);
    // gu1 = max(gu1, g[v][1]);
  }

  // a[u] - gu0 + gu1 = 0;
  pair<ll, ll> val[4 * B];
  for (int i = 0; i < B; ++i) {
    val[i] = make_pair(gu1[i] + a[u], gu1[i]);
    val[i].first -= min(gu1[i] + a[u], 0ll);
    val[i].second -= min(gu1[i] + a[u], 0ll);
  }
  for (int i = 0; i < B; ++i) {
    val[i + B] = make_pair(gu0[i], gu0[i] - a[u]);
    val[i + B].first -= min(gu0[i] - a[u], 0ll);
    val[i + B].second -= min(gu0[i] - a[u], 0ll);
  }

  for (int i = 0; i < B; ++i) {
    ll d = (gu1[i] + gu1[i == 0 ? 0 : i - 1]) / 2;
    val[i + 2 * B] = make_pair(d + a[u], d);
    val[i + 2 * B].first -= min(d + a[u], 0ll);
    val[i + 2 * B].second -= min(d + a[u], 0ll);
  }
  for (int i = 0; i < B; ++i) {
    ll d = (gu0[i] + gu0[i == 0 ? 0 : i - 1]) / 2;
    val[i + 3 * B] = make_pair(d, d - a[u]);
    val[i + 3 * B].first -= min(d - a[u], 0ll);
    val[i + 3 * B].second -= min(d - a[u], 0ll);
  }
  // auto val0 = make_pair(gu1 + a[u], gu1);
  // val0.first -= min(gu1 + a[u], 0ll);
  // val0.second -= min(gu1 + a[u], 0ll);

  // auto val1 = make_pair(gu0, gu0 - a[u]);
  // val1.first -= min(gu0 - a[u], 0ll);
  // val1.second -= min(gu0 - a[u], 0ll);

  // auto val2 = make_pair(su1 + a[u], su1);
  // val2.first -= min(su1 + a[u], 0ll);
  // val2.second -= min(su1 + a[u], 0ll);

  // auto val3 = make_pair(su0, su0 - a[u]);
  // val3.first -= min(su0 - a[u], 0ll);
  // val3.second -= min(su0 - a[u], 0ll);
  ll real[4 * B];
  for (int i = 0; i < 4 * B; ++i) {
    real[i] = val[i].first + val[i].second;
  }
  // ll real0 = val0.first + val0.second;
  // ll real1 = val1.first + val1.second;
  // ll real2 = val2.first + val2.second;
  // ll real3 = val3.first + val3.second;
  // f[u] += g[u][0];
  // f[u] += g[u][1];
  for (int v : G[u]) {
    if (v == fa) continue;
    for (int i = 0; i < 4 * B; ++i) {
      real[i] -= min(val[i].first, g[v][0]);
      real[i] -= min(val[i].second, g[v][1]);
    }
    // real0 -= min(val0.first, g[v][0]);
    // real0 -= min(val0.second, g[v][1]);

    // real1 -= min(val1.first, g[v][0]);
    // real1 -= min(val1.second, g[v][1]);

    // real2 -= min(val2.first, g[v][0]);
    // real2 -= min(val2.second, g[v][1]);

    // real3 -= min(val3.first, g[v][0]);
    // real3 -= min(val3.second, g[v][1]);
  }


  pair<ll, pair<ll, ll>> tmp = make_pair(inf, make_pair(-inf, -inf));
  for (int i = 0; i < 4 * B; ++i) {
    auto x = make_pair(real[i], val[i]);
    if (tmp.first > x.first || (tmp.first == x.first && tmp.second < x.second)) {
      tmp = x;
    }
  }
  // for (auto x : {make_pair(real0, val0), make_pair(real1, val1), make_pair(real2, val2), make_pair(real3, val3)}) {
  //   if (tmp.first > x.first || (tmp.first == x.first && tmp.second < x.second)) {
  //     tmp = x;
  //   }
  // }
  f[u] += tmp.first;
  g[u][0] = tmp.second.first;
  g[u][1] = tmp.second.second;
}

mt19937 rnd(time(0));

void solve_main() {
  cin >> n;
  // n = 5;
  // cerr << n << '\n';
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
    // a[i] = rnd() % (1000);
    // if (rnd() & 1) a[i] = -a[i];
    // cerr << a[i] << ' ';

    G[i].clear();
  }
  // cerr << '\n';
  for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    // u = i + 1, v = rnd() % i + 1;
    // cerr << u << ' ' << v << '\n';
    G[u].push_back(v);
    G[v].push_back(u);
  }
  ll ans = inf;
  for (int i = 1; i <= 10; ++i) {
    int x = rnd() % n + 1;
    dfs(x, -1);
    ans = min(ans, f[x]);
  }
  // dfs(2, -1);

  // ll ans = f[2];

  // for (int i = 1; i <= n; ++i) {
  //   dfs(i, -1);
  //   cerr << f[i] << ' ';
  //   // assert(f[i] == ans);
  // }

  cout << ans << '\n';
}

int main() {
#ifdef LOCAL
  assert(freopen("test.in", "r", stdin));
  assert(freopen("test.out", "w", stdout));
#endif
  cin.tie(nullptr)->sync_with_stdio(false);
  int T = 1000;
  cin >> T;
  while (T--) {
    solve_main();
  }
  return 0;
}


