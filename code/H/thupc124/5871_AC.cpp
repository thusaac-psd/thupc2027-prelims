#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

constexpr int N = 2e6 + 10;

int n, a[N];
i64 f[N][2], ans;
vector<int> to[N];

void dfs(int u, int fa) {
	f[u][0] = a[u];
	f[u][1] = -a[u];
	ans = max(ans, (i64)abs(a[u]));
	for (int v : to[u]) {
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		ans = max(ans, abs(f[u][0] + f[v][1]));
		ans = max(ans, abs(f[u][1] + f[v][0]));
		f[u][0] = max(f[u][0], a[u] + f[v][1]);
		f[u][0] = max(f[u][0], f[v][0]);
		f[u][1] = max(f[u][1], -a[u] + f[v][0]);
		f[u][1] = max(f[u][1], f[v][1]);
	}
}

void solve() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		to[i].clear();
	}
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		to[u].emplace_back(v);
		to[v].emplace_back(u);
	}
	ans = 0;
	dfs(1, 0);
	cout << ans << endl;
}

int main() {
	int T;
	cin >> T;
	while (T--) {
		solve();
	}
	return 0;
}