#include <bits/stdc++.h>
#define pb emplace_back
#define fst first
#define scd second
#define mkp make_pair
#define mems(a, x) memset((a), (x), sizeof(a))

using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;
using ldb = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

const int maxn = 2000100;
const ll inf = 0x3f3f3f3f3f3f3f3fLL;

ll n, a[maxn], f[maxn][3][3];
vector<int> G[maxn];

void dfs(int u, int t) {
	f[u][0][0] = -a[u];
	f[u][1][1] = 0;
	f[u][2][2] = a[u];
	for (int v : G[u]) {
		if (v == t) {
			continue;
		}
		dfs(v, u);
		ll g[3][3] = {-inf, -inf, -inf, -inf, -inf, -inf, -inf, -inf, -inf};
		for (int i = -1; i <= 1; ++i) {
			for (int j = -1; j <= 1; ++j) {
				for (int k = -1; k <= 1; ++k) {
					for (int l = -1; l <= 1; ++l) {
						int ni = i + max(k, 0), nj = j + min(l, 0);
						if (abs(ni) > 1 || abs(nj) > 1) {
							continue;
						}
						g[ni + 1][nj + 1] = max(g[ni + 1][nj + 1], f[u][i + 1][j + 1] + f[v][k + 1][l + 1]);
					}
				}
			}
		}
		for (int i = 0; i <= 2; ++i) {
			for (int j = 0; j <= 2; ++j) {
				f[u][i][j] = g[i][j];
			}
		}
	}
}

void solve() {
	scanf("%lld", &n);
	for (int i = 1; i <= n; ++i) {
		scanf("%lld", &a[i]);
		vector<int>().swap(G[i]);
		mems(f[i], -0x3f);
	}
	for (int _ = 1, u, v; _ < n; ++_) {
		scanf("%d%d", &u, &v);
		G[u].pb(v);
		G[v].pb(u);
	}
	dfs(1, 0);
	ll ans = -inf;
	for (int i = 0; i <= 2; ++i) {
		for (int j = 0; j <= 2; ++j) {
			ans = max(ans, f[1][i][j]);
		}
	}
	printf("%lld\n", ans);
}

int main() {
	int T = 1;
	scanf("%d", &T);
	while (T--) {
		solve();
	}
	return 0;
}
