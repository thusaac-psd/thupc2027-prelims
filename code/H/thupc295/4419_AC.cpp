#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
typedef long long LL;
const int N = 2e6 + 5;
const LL inf = 1e18;
inline void cmax(LL &x, LL y) { x = max(x, y); }
int n, a[N];
LL dp[N][2][2], tmp[3][3], son[3][3]; // 0 -1 0 1
vector<int> g[N];

void dfs(int x, int fa) {
  for (auto y : g[x]) if (y != fa) dfs(y, x);
  memset(son, -0x3f, sizeof son), son[0][0] = 0;
  for (auto y : g[x]) if (y != fa) {
    memset(tmp, 0, sizeof tmp);
    rep (p, 0, 1) rep (q, 0, 1)
      rep (u, 0, 2 - p) rep (v, 0, 2 - q)
        cmax(tmp[p + u][q + v], dp[y][p][q] + son[u][v]);
    rep (i, 0, 2) rep (j, 0, 2) son[i][j] = tmp[i][j];
  }
  rep (i, 0, 1) rep (j, 0, 1) dp[x][i][j] = son[i][j];
  rep (i, 0, 2) cmax(dp[x][1][i == 2], son[0][i] - a[x]);
  rep (i, 0, 2) cmax(dp[x][i == 2][1], son[i][0] + a[x]);
}

void fakemain() {
  cin >> n;
  rep (i, 1, n) cin >> a[i], g[i].clear();
  rep (i, 1, n - 1) {
    int u, v; cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
  }
  dfs(1, 0);
  LL ans = -inf;
  rep (i, 0, 1) rep (j, 0, 1) ans = max(ans, dp[1][i][j]);
  cout << ans << '\n';
}

signed main() {
  cin.tie(0)->ios::sync_with_stdio(0), cout.tie(0);
  int T = 1;
  cin >> T;
  while (T --) fakemain();
}