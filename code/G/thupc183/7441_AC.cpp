#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, m, s, q, u[600471], v[600471], w[600471], vis1[300471], vis2[300471], ans, fa[300471];
vector<tuple<int, int, int>> V, G[300471], G2[300471];

void dfs(int u) {
	if (vis1[u]) {
		return;
	}
	vis1[u] = 1;
	for (auto [v, _, __] : G[u]) {
		dfs(v);
	}
}

void dfs2(int u) {
	if (vis2[u]) {
		return;
	}
	vis2[u] = 1;
	for (auto [v, _, __] : G2[u]) {
		dfs2(v);
	}
}

int find(int u) {
	return u == fa[u] ? u : fa[u] = find(fa[u]);
}

signed main() {
	scanf("%lld%lld", &n, &m);
	for (int i = 0; i < m; i++) {
		scanf("%lld%lld%lld", &u[i], &v[i], &w[i]);
	}
	scanf("%lld%lld", &s, &q);
	for (int i = m; i < m + q; i++) {
		scanf("%lld", &u[i]);
		v[i] = 0;
		w[i] = 1e18;
	}
	m += q;
	for (int i = 0; i < m; i++) {
		G[u[i]].emplace_back(v[i], w[i], i);
		G2[v[i]].emplace_back(u[i], w[i], i);
	}
	dfs(s);
	dfs2(0);
	for (int i = 0; i < m; i++) {
		if (!vis1[u[i]] || !vis2[v[i]]) {
		} else {
			V.emplace_back(w[i], u[i], v[i]);
		}
	}
	for (int i = 0; i <= n; i++) {
		fa[i] = i;
	}
	sort(V.begin(), V.end(), greater<>());
	for (auto [w, u, v] : V) {
		if (find(u) != find(v)) {
			fa[find(u)] = find(v);
		} else {
			ans += w;
		}
	}
	printf("%lld\n", ans);
}
