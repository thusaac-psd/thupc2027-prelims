#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6 + 10;
int T, n, a[N], b[N], ans, f[N], g[N], sum;
basic_string<int> G[N];
void dfs1(int u, int fa) {
	f[u] = b[u];
	for (auto v : G[u])
		if (v != fa)
			dfs1(v, u), f[u] = max(f[u], f[v]);
}
void chk(int x, int& s, int& m1, int& m2) {
	s += x;
	if (x > m1) m2 = m1, m1 = x;
	else if (x > m2) m2 = x;
}
void dfs2(int u, int fa) {
	int s = 0, m1 = 0, m2 = 0;
	for (auto v : G[u])
		if (v != fa) chk(f[v], s, m1, m2); else chk(g[u], s, m1, m2);
	sum -= max(0ll, s - m1 - m2 - b[u]);
	for (auto v : G[u])
		if (v != fa) {
			sum += max(0ll, b[v] - b[u]);
			g[v] = max(max(g[u], b[u]), f[v] == m1 ? m2 : m1);
			dfs2(v, u);
		}
}
int solve() {
	dfs1(1, 0);
	g[1] = 0; sum = b[1];
	dfs2(1, 0);
	return sum;
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	for (cin >> T; T--; ) {
		cin >> n; ans = 0;
		for (int i = 1; i <= n; ++i)
			cin >> a[i], G[i].clear();
		memset(f, 0, sizeof(int) * (n + 10));
		memset(g, 0, sizeof(int) * (n + 10));
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		for (int i = 1; i <= n; ++i)
			b[i] = max(0ll, a[i]);
		ans += solve();
		for (int i = 1; i <= n; ++i)
			b[i] = max(0ll, -a[i]);
		ans += solve();
		// cerr << "g: ";
		// for (int i = 1; i <= n; ++i)
		// 	cerr << g[i] << " \n"[i == n];
		cout << ans << '\n';
	}
	return 0;
}