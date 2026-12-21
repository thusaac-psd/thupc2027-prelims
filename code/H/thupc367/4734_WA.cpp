#include <bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using i64 = long long;
using pii = pair<i64, i64>;

const int N = 2E6 + 10;

int n;
int a[N];
std::vector<int> tree[N];
pii dp[N];

void dfs(int u, int fa) {
	i64 mx = 0, my = 0, cmx = 0, cmy = 0;
	for (int v : tree[u]) {
		if (v == fa) continue;
		dfs(v, u);
		i64 x = dp[v].se, y = x - a[v];
		if (x > mx) cmx = mx, mx = x;
		else if (x > cmx) cmx = x;
		if (y > my) cmy = my, my = y;
		else if (y > cmy) cmy = y;
	}
	dp[u].se = max({cmx, cmy + a[u], min(mx, my + a[u])});
	dp[u].fi = dp[u].se + dp[u].se - a[u];
	for (int v : tree[u]) {
		if (v == fa) continue;
		dp[u].fi += dp[v].fi - min(dp[u].se, dp[v].se);
		dp[u].fi -= min(dp[u].se - a[u], dp[v].se - a[v]);
	}
}

void solve() {
	cin >> n;

	for (int i = 1; i <= n; i ++)
		cin >> a[i], tree[i].clear();

	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		tree[u].emplace_back(v);
		tree[v].emplace_back(u);
	}

	dfs(1, -1);

	cout << dp[1].fi << '\n';
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);

	int T;
	cin >> T;

	while (T -- ) solve();

	return 0;
}