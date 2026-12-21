#include <bits/stdc++.h>

using LL = long long;
const int N = 3e5 + 5;
const int M = 3e5 + 5;

struct Edge {
	int x, y, w;
};

int n, m;
Edge edg[M];
int s, l;
bool isq[N];

std::vector <int> adj[N];
void addE (int x, int y) {
	adj[x].push_back(y);
}

bool vis[N];
void dfs (int x) {
	vis[x] = 1;
	for (auto y : adj[x])
		if (!vis[y])
			dfs(y);
}

bool rmv[N];
int f[N];

int find (int x) {
	return f[x] == x ? x : f[x] = find(f[x]);
}

int main () {
	
	std::cin.tie(nullptr);
	std::ios::sync_with_stdio(0);
	
	std::cin >> n >> m;
	for (int i = 1, x, y, w; i <= m; ++ i) {
		std::cin >> x >> y >> w;
		edg[i] = {x, y, w};
	}
	std::cin >> s >> l;
	for (int i = 1, x; i <= l; ++ i) {
		std::cin >> x;
		isq[x] = 1;
		rmv[x] = 1;
	}
	
	for (int i = 1; i <= m; ++ i) {
		auto [x, y, w] = edg[i];
		if (isq[x]) x = n + 1;
		if (isq[y]) y = n + 1;
		addE(x, y);
	}
	dfs(s);
	for (int i = 1; i <= n + 1; ++ i)
		if (!vis[i]) rmv[i] = 1;
	
	for (int i = 1; i <= n; ++ i)
		adj[i].clear(), vis[i] = 0;
	
	
	for (int i = 1; i <= m; ++ i) {
		auto [x, y, w] = edg[i];
		if (isq[x]) x = n + 1;
		if (isq[y]) y = n + 1;
		addE(y, x);
	}
	dfs(n + 1);
	for (int i = 1; i <= n + 1; ++ i)
		if (!vis[i]) rmv[i] = 1;
	
	for (int i = 1; i <= n + 1; ++ i)
		f[i] = i;
	LL sum = 0, treesum = 0, lst = 0;
	std::sort(edg + 1, edg + m + 1, [&](const Edge &lhs, const Edge &rhs) {
		return lhs.w > rhs.w;
	});
	for (int i = 1; i <= m; ++ i) {
		auto [x, y, w] = edg[i];
		if (isq[x]) x = n + 1;
		if (isq[y]) y = n + 1;
		if (rmv[x] || rmv[y])
			continue;
		sum += w;
		if (find(x) != find(y)) {
			f[find(x)] = find(y);
			treesum += w;
			lst = w;
		}
	}
	
	std::cout << sum - (treesum) << "\n";
	
	return 0;
}