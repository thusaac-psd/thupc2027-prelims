#include<bits/stdc++.h>
using namespace std;
#define int long long
#define bs bitset<2005>
const int mod = 1e9 + 7;

int fast_power(int a, int b) {
	int ans = 1;
	while(b) {
		if(b & 1) ans = ans * a % mod;
		a = a * a % mod; b >>= 1;
	}
	return ans;
}

void solve() {
	int n, k; cin >> n >> k;
	vector<vector<int> > G(n + 1);
	for(int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		G[u].push_back(v), G[v].push_back(u);
	}
	vector<int> a(n + 1), p(n + 1);
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= n; i++) p[i] = i;
	sort(p.begin() + 1, p.end(), [&](int x, int y) { return a[x] < a[y]; });
	vector<vector<int> > sub(n + 1), LCA(n + 1, vector<int>(n + 1));
	vector<int> dep(n + 1);
	auto dfs = [&](auto &&self, int u, int fa) -> void {
		dep[u] = dep[fa] + 1; sub[u].push_back(u);
		for(auto v : G[u]) {
			if(v == fa) continue;
			self(self, v, u);
			for(auto x : sub[u])
				for(auto y : sub[v])
					LCA[x][y] = LCA[y][x] = u;
			for(auto y : sub[v]) sub[u].push_back(y);
		}
	}; dfs(dfs, 1, 0);
	vector<bs> ok(n + 1);
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= i; j++) {
			if(i == j) ok[i][j] = 1;
			if(a[p[i]] - a[p[j]] == k + dep[p[i]] + dep[p[j]] - dep[LCA[p[i]][p[j]]] * 2)
				ok[i][j] = ok[j][i] = 1;
		}
	vector<bs> pre(n + 1), suf(n + 1);
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= i; j++) pre[i][j] = 1;
		for(int j = i; j <= n; j++) suf[i][j] = 1;
	}
	int ans = n;
	for(int l = 1; l <= n; l++)
		for(int r = l + 1; r <= n; r++) {
			if(ok[l][r]) {
				int cnt = (ok[l] & ok[r] & pre[r - 1] & suf[l + 1]).count();
				(ans += fast_power(2, cnt)) %= mod;
			}
		}
	cout << ans << '\n';
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	// For Problem with file IO
	// #ifndef CPH
	//   freopen(".in", "r", stdin);
	//   freopen(".out", "w", stdout);
	// #endif
	int t = 1;
	cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}