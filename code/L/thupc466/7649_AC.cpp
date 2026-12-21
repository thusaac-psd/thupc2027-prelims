
# include <iostream>
# include <cstdio>
# include <cmath>
# include <algorithm>
# include <cstring>
# include <vector>
# include <map>
# include <random>
# include <set>
# include <unordered_map>
# include <queue>
# include <cassert>
using namespace std;
const int MAXN = 2e3 + 10, PR = 1e9 + 7;
int n, k, w[MAXN], pw[MAXN];
int inv[MAXN];
int fast_pow(int x, int y, int res = 1) {
	while (y) {
		if( y & 1) res = 1ll * res * x % PR;
		x = 1ll * x *x % PR;
		y >>= 1;
	}
	return res;
}
vector<int> vec[MAXN];
int dep[MAXN];
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	for (int v : vec[u]) {
		if (v == fa) continue;
		dfs(v, u);
	}
}
int ans = 0, r;
bool cmp(int x, int y) {
	return (w[x] < w[y] || (w[x] == w[y] && x < y));
}
void dfs2(int u, int fa, int cnt) {
	dep[u] =dep[fa] + 1;
	if (u != r && dep[u] == w[u] - w[r] && cmp(r, u)) {
		ans = (ans + pw[cnt]) % PR;
		cnt++;
	}
	for (int v : vec[u]) {
		if (v == fa) continue;
		dfs2(v, u, cnt);
	}
}
int c[MAXN], h, d;
// i子树，合法点，距离i为h
int st[MAXN], top = 0;
int f[MAXN], g[MAXN];
void dfs3(int u, int fa) {
	st[++top] = u;
	dep[u] = dep[fa] + 1;
	if (cmp(r, u) && w[u] - w[r] == dep[u] - d) {
		c[st[top - h + 1]]++;
	}
	for (int v : vec[u]) {
		if (v == fa) continue;
		dfs3(v, u);
	}
	top--;
}
void dfs4(int u, int fa) {
	int mul = 1;
	for (int v : vec[u]) {
		if (v == fa) continue;
		dfs4(v, u);
		mul = 1ll * mul * (c[v] + 1) % PR;
		// c[v] + 1 / g[v]
	}
	f[u] = mul;
	g[u] = 0;
	for (int v : vec[u]) {
		if (v == fa) continue;
		f[u] = (f[u] + 1ll * mul * inv[c[v] + 1] % PR * g[v]) % PR;
		g[u] = (g[u] + g[v]) % PR;
	}
	for (int v : vec[u]) {
		if (v == fa) continue;
		f[u] = (f[u] - g[v]) % PR;
	}
	f[u]--;
	g[u] = (g[u] + f[u]) % PR;
}
void solve() {
	cin >> n >> k;
	dep[0] = -1;
	pw[0] = 1;
	for (int i = 1; i <= n; i++) pw[i] = 1ll * pw[i - 1] * 2 % PR;
	for (int i = 1; i <= n; i++) inv[i] = fast_pow(i, PR - 2);
	for (int i = 1; i <= n; i++) vec[i].clear();
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}
	// cout << (k % 2) << endl ;
	if (k > 0 || (k < 0 && (k % 2 == -1))) {
		int ans = n;
		for (int i = 1; i <= n; i++) {
			dfs(i, 0);
			// if (i == 1) cout << dep[1] << endl ;
			for (int j = i + 1; j <= n; j++) {
				if (dep[j] + k == abs(w[i] - w[j])) ans++;
			}
		}
		cout << ans << endl ;
		return ;
	}
	if (k == 0) {
		ans = n;
		for (int i = 1; i <= n; i++) {
			r = i;
			dfs2(i, 0, 0);
		}
		cout << ans << endl ;
		return ;
	}
	ans = 0;
	h = -k / 2;
	d = -k;
	for (int i = 1; i <= n; i++) {
		r = i; top = 0;
		for (int j = 1; j <= n; j++) c[j] = 0;
		dfs3(i, 0);
		dfs4(i, 0);
		ans = (ans + g[i] + 1) % PR;
		// cout << f[2] << " " << g[3] << " " << g[4] << " " << g[2] << " " << f[1] <<  endl; 
		// cout << ans << endl ;
	}
	cout << (ans + PR )% PR << endl ;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while (T--) {
		solve();
	}

	return 0;
}