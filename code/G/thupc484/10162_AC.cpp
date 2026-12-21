#include <bits/stdc++.h>
using i64 = long long;
int main() {
	// freopen("in.txt", "r", stdin);
	// freopen("std.txt", "w", stdout);
	std::ios::sync_with_stdio(false), std::cin.tie(0);
	int n, m, s, l;
	std::cin >> n >> m;
	std::vector<std::tuple<int, int, int>> edges;
	std::vector<std::vector<int>> G(n), T(n);
	for(int i = 0; i < m; i ++)  {
		int u, v, w;
		std::cin >> u >> v >> w;
		u --, v --;
		G[u].emplace_back(v);
		T[v].emplace_back(u);
		edges.emplace_back(w, u, v);
	}
	std::cin >> s >> l;
	std::vector<int> q(l);
	s --;
	for(int i = 0; i < l; i ++) {
		std::cin >> q[i];
		q[i] --;
	}

	auto bfs = [&] (std::vector<int> s, auto G) {
		std::vector<int> vis(n);
		std::queue<int> q;
		for(auto x : s) vis[x] = 1, q.emplace(x);
		while(!q.empty()) {
			int u = q.front(); q.pop();
			for(auto v : G[u]) {
				if(!vis[v]) {
					vis[v] = 1;
					q.emplace(v);
				}
			}
		}
		return vis;
	};
	auto vis = bfs({s}, G);
	auto vis2 = bfs(q, T);
	for(int i = 0; i < n; i ++) {
		vis[i] &= vis2[i];
	}
	std::vector<int> fa(n);
	std::iota(fa.begin(), fa.end(), 0);
	std::function<int(int)> find = [&] (int x) {
		return fa[x] == x ? x : fa[x] = find(fa[x]);
	};
	for(int i = 1; i < l; i ++) {
		fa[q[i]] = q[0];
	}
	std::sort(edges.rbegin(), edges.rend());
	i64 ans = 0;
	for(auto [w, u, v] : edges) {
		if(vis[u] && vis[v]) {
			int x = find(u), y = find(v);
			if(x != y) {
				fa[x] = y;
			} else {
				ans += w;
			}
		}
	}
	std::cout << ans << '\n';
	return 0;
}