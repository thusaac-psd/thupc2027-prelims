#include <bits/stdc++.h>
#define int long long
#define rd read()
using namespace std;
inline int read() {
	int x = 0, f = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-') f = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
	return x * f;
}
const int N = 2e6 + 5;
int n, a[N], w1[N], w2[N], f[N];
vector<int> g[N];
inline void dfs(int u, int fa) {
	vector<array<int, 2>> t; t.push_back({0, 0});
	for (int v : g[u]) if (v != fa) dfs(v, u), t.push_back({w1[v], w2[v]});
	for (auto [x, y] : t) {
		int k = a[u] + x, res = x + k;
		if (k >= 0) {
			for (int v : g[u]) if (v != fa) //(x,k)
				res += f[v] - min(x, w1[v]) - min(k, w2[v]);
			if (res < f[u] || (x + k > w1[u] + w2[u] && f[u] == res)) f[u] = res, w1[u] = x, w2[u] = k;
		}
		k = y - a[u], res = k + y;
		if (k >= 0) {
			for (int v : g[u]) if (v != fa)
				res += f[v] - min(k, w1[v]) - min(y, w2[v]);
			if (res < f[u] || (k + y > w1[u] + w2[u] && f[u] == res)) f[u] = res, w1[u] = k, w2[u] = y;
		}
	}
}
inline void solve() {
	n = rd;
	for (int i = 1; i <= n; ++i) a[i] = rd, g[i].clear(), f[i] = 1e18, w1[i] = w2[i] = 0;
	for (int i = 1, u, v; i < n; ++i)
		u = rd, v = rd, g[u].push_back(v), g[v].push_back(u);
	dfs(1, 0);
	cout << f[1] << '\n';
}
signed main() {
//	ios::sync_with_stdio(0); cin.tie(0), cout.tie(0);
	int T = rd; while (T--) solve();	
	return 0;
}