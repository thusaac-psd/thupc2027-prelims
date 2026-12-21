#include <bits/stdc++.h>

#define int long long

#define mp(a, b) std::make_pair((a), (b))

const int mod = 1e9 + 7;

void add(int &x, int y) {
	x += y;
	if (x < 0) x += mod;
	if (x >= mod) x -= mod;
}

const int N = 2e3;

int n, k, ans;

int a[N + 5];

int pow2[N + 5];

std::vector<int> g[N + 5];

std::vector<int> p;

int cnt[N + 5];

void dfs2(int u, int fa, int z, int d) {
	p.push_back(u);
	if (mp(a[u], u) > mp(a[z], z) && a[u] - a[z] == d + k) {
		if (k > 0) {
			add(ans, 1);
		} else {
			if ((int)p.size() - 1 >= -k / 2) {
				cnt[p[p.size() - 1 - -k / 2]]++;
			}
		}
	}
	for (int v : g[u]) {
		if (v != fa) {
			dfs2(v, u, z, d + 1);
		}
	}
	p.pop_back();
}

void dfs3(int u, int fa, int now) {
	add(ans, now * (pow2[cnt[u]] - 1) % mod);
	now = now * pow2[cnt[u]] % mod;
	for (int v : g[u]) {
		if (v != fa) {
			dfs3(v, u, now);
		}
	}
}

void solve() {
	std::cin >> n >> k;
	
	for (int i = 1; i <= n; i++) {
		g[i].clear();
	}
	
	for (int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	
	for (int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	
	ans = n;
	
	for (int z = 1; z <= n; z++) {
		for (int i = 1; i <= n; i++) {
			cnt[i] = 0;
		}
		dfs2(z, 0, z, 0);
		dfs3(z, 0, 1);
	}
	
	std::cout << ans << '\n';
}

signed main() {
	#ifdef LOCAL
		freopen("data.in", "r", stdin);
//		freopen("data.out", "w", stdout);
	#endif
	
	pow2[0] = 1;
	for (int i = 1; i <= N; i++) {
		pow2[i] = pow2[i - 1] * 2 % mod;
	}
	
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	int t = 1;
	
	std::cin >> t;
	
	while (t--) {
		solve();
	}
	
	return 0;
}
