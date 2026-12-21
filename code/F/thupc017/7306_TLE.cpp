#include <bits/stdc++.h>
#define lb(x) (x&-x)
#define L(i,j,k) for(int i=(j);i<=(k);++i)
#define R(i,j,k) for(int i=(j);i>=(k);--i)
#define int long long

namespace qazabcdef1111 {
using namespace std;
using i64 = long long;

typedef pair<int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
void chmin(int &x, int c) { x = min(x, c); }
void chmax(int &x, int c) { x = max(x, c); }

const int maxn = 1e6 + 10, mod = 998244353;
int N, sum, A[maxn], tot, fa[maxn], mn[maxn], p[maxn];
set<pii> S; vector<int> adj[maxn]; vector<vector<int>> ans;
void dfs(int u) {
  mn[u] = u; vector<int> g;
  for (auto v : adj[u]) dfs(v), g.push_back(mn[v]), chmin(mn[u], mn[v]);
  if (g.size() >= 2) ans.push_back(g);
}

void solve() {
  cin >> N, S.clear(), sum = 0, tot = N + 1, ans.clear();
  L (i, 1, N * 3) fa[i] = mn[i] = 0;
  L (i, 1, N) cin >> A[i], p[i] = i, sum += A[i];
  S.insert({sum, N + 1});
  sort(p + 1, p + 1 + N, [](int i, int j){ return A[i] > A[j]; });
  L (i, 1, N) {
    int X = A[p[i]], val = -1, l = -1;
    for (auto it = prev(S.end()); ; it = prev(it)) {
      int tmp = it->first;
      if (tmp % X == 0) {
        int d = tmp / X;
        while (d % 2 == 0) d /= 2;
        while (d % 3 == 0) d /= 3;
        if (d == 1) val = it->first, l = it->second;
      }
      if (val != -1) break;
      if (it == S.begin()) break;
    }
    if (val == -1) {
      return cout << "No\n", void();
    }
    S.erase({val, l});
    // cerr << "!!: " << X << ' ' << val << '\n';
    int d = val / X;
    int m = 1;
    while (d % 2 == 0) {
      m *= 2;
      fa[++tot] = l;
      S.insert({val / m, tot});
      fa[++tot] = l;
      l = tot;
      d /= 2;
    }
    while (d % 3 == 0) {
      m *= 3;
      fa[++tot] = l;
      S.insert({val / m, tot});
      fa[++tot] = l;
      S.insert({val / m, tot});
      fa[++tot] = l;
      l = tot;
      d /= 3;
    }
    fa[p[i]] = l;
  }
  L (i, 1, tot) adj[fa[i]].push_back(i);
  dfs(N + 1);
  cout << "Yes\n";
  cout << ans.size() << '\n';
  for (auto vec : ans) {
    cout << vec.size() << ' ';
    L (i, 0, (int)vec.size() - 1) cout << vec[i] << " \n"[i == (int)vec.size() - 1];
  }
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T = 1; cin >> T;
  while (T--)solve();
  return 0;
}
} signed main() {
  return qazabcdef1111::main();
}