#include <bits/stdc++.h>
using namespace std;
#define fre(x) freopen(#x".in", "r", stdin); freopen(#x".out", "wb", stdout)
#define ck(x)  { cout << "check " << x << endl;}
#define int long long
#define double long double
#define inf 0x3fffffffffffffff

struct DSU {
	vector<int> f, siz;
	DSU() {}
	DSU(int n) : f(n + 1), siz(n + 1) {
		for(int i = 0; i <= n; i++) {
			f[i] = i;
			siz[i] = 1;
		}
	}
	int find(int x) {
		return x == f[x] ? x : f[x] = find(f[x]);
	}
	bool same(int x, int y) {
		return find(x) == find(y);
	}
	bool merge(int x, int y) {
		x = find(x);
		y = find(y);
		if (x == y) {
			return false;
		}
		if (siz[x] < siz[y]) {
			swap(x, y);
		}
		siz[x] += siz[y];
		f[y] = x;
		return true;
	}
	int size(int x) {
		return siz[find(x)];
	}
};


//-------------- templates above --------------


void solve() {
	int n, m;
	cin >> n >> m;
	vector<array<int, 3>> E;
	vector<vector<int>> adj(n + 1), rev(n + 1);
	for (int i = 0; i < m; i++) {
		int x, y, w;
		cin >> x >> y >> w;
		E.push_back({w, x, y});
		adj[x].push_back(y);
		rev[y].push_back(x);
	}
	int s, l;
	cin >> s >> l;
	vector<int> T(l);
	for (int i = 0; i < l; i++) {
		cin >> T[i];
	}
	vector<int> vis1(n + 1), vis2(n + 1);
	auto dfs1 = [&] (auto self, int x) -> void {
		vis1[x] = true;
		for (auto y : adj[x]) {
			if (!vis1[y]) {
				self(self, y);
			}
		}
	};
	dfs1(dfs1, s);
	auto dfs2 = [&] (auto self, int x) -> void {
		vis2[x] = true;
		for (auto y : rev[x]) {
			if (!vis2[y]) {
				self(self, y);
			}
		}
	};
	for (auto x : T) {
		if (!vis2[x]) {
			dfs2(dfs2, x);
		}
	}
	vector<array<int, 3>> e;
	for (auto [w, x, y] : E) {
		if (vis1[x] && vis2[y]) {
			e.push_back({w, x, y});
		}
	}
	sort(e.begin(), e.end(), greater());
	DSU dsu(n);
	for (int i = 1; i < l; i++) {
		dsu.merge(T[i - 1], T[i]);
	}
	int ans = 0;
	for (auto [w, x, y] : e) {
		if (dsu.merge(x, y) == 0) {
			ans += w;
		}
	}
	cout << ans << "\n";
}


signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T = 1;
	while (T--) {
		solve();
	}
	return 0;
}