#include <bits/stdc++.h>
using namespace std;
const int MAXN = 300005;
vector<int> G[MAXN], iG[MAXN];
vector<array<int, 3>> E;
bool vis1[MAXN], vis2[MAXN];
namespace dsu {
	int fa[MAXN]; void build(int n) {for (int i = 1; i <= n; i++) fa[i] = i;}
	int findfa(int a) {return fa[a] == a ? a : fa[a] = findfa(fa[a]);}
	void merge(int u, int v) {fa[findfa(u)] = findfa(v);}
}
int main() {
	int n, m; scanf("%d %d", &n, &m);
	for (int i = 1; i <= m; i++) {
		int u, v, w; scanf("%d %d %d", &u, &v, &w);
		G[u].push_back(v); iG[v].push_back(u);
		E.push_back({w, u, v});
	}
	dsu::build(n); int s; scanf("%d", &s);
	queue<int> q; q.push(s); vis1[s] = 1; while (q.empty() == 0) {
		int u = q.front(); q.pop(); for (int v : G[u]) if (vis1[v] == 0) {
			vis1[v] = 1; q.push(v);
		}
	}
	int l; scanf("%d", &l); int g = 0; while (l--) {
		int x; scanf("%d", &x); if (g) dsu::merge(g, x);
		g = x; vis2[x] = 1; q.push(x);
	}
	while (q.empty() == 0) {
		int u = q.front(); q.pop(); for (int v : iG[u]) if (vis2[v] == 0) {
			vis2[v] = 1; q.push(v);
		}
	}

	if (vis2[s] == 0) return puts("0"), 0;

	sort(E.begin(), E.end(), greater<>()); long long ans = 0;
	for (auto &e : E) {
		if (vis1[e[1]] && vis1[e[2]] && vis2[e[1]] && vis2[e[2]]) {
			if (dsu::findfa(e[1]) != dsu::findfa(e[2])) dsu::merge(e[1], e[2]);
			else ans += e[0];
		}
	} printf("%lld\n", ans);
}