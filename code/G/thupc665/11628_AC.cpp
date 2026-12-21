#include <bits/stdc++.h>
using namespace std;
#define eb emplace_back
const int N = 3e5 + 10;
struct E { int u, v, w; } e[N];
vector<int> g[N], rg[N];
int fa[N], sz[N], Q[N];
bool f[N], f2[N];
int find(int x) {
    return fa[x] != x ? fa[x] = find(fa[x]) : x;
}
inline bool merge(int x, int y) {
	x = find(x), y = find(y);
	if(x == y) return 0;
	if(sz[x] < sz[y]) swap(x, y);
	fa[y] = x, sz[x] += sz[y];
	return 1;
}
signed main() {
	cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
	int n, m, s, l;
	cin >> n >> m;
	for(int i = 0; i < m; ++i) {
		cin >> e[i].u >> e[i].v >> e[i].w;
		g[e[i].u].eb(i), rg[e[i].v].eb(i);
	}
	cin >> s >> l;
	for(int i = 1; i <= l; ++i) cin >> Q[i];
	queue<int> q;
	f[s] = 1, q.push(s);
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int id : g[u]) {
			int v = e[id].v;
			if(f[v]) continue;
			f[v] = 1, q.push(v);
		}
	}
	for(int v : Q)
		f2[v] = 1, q.push(v);
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int id : rg[u]) {
			int v = e[id].u;
			if(f2[v]) continue;
			f2[v] =1, q.push(v);
		}
	}
	vector<int> ok;
	for(int i = 0; i < m; ++i)
		if(f[e[i].u] && f2[e[i].v]) ok.eb(i);
	sort(ok.begin(), ok.end(), [&](int a, int b) { return e[a].w > e[b].w; });
	for(int i = 0; i <= n; ++i) fa[i] = i, sz[i] = 1;
	for(int v : Q)
		if(f[v]) merge(0, v);
	long long ans = 0;
	for(int i : ok) {
		int u = e[i].u, v = e[i].v;
		if(!merge(u, v)) ans += e[i].w;
	}
	cout << ans << '\n';
	return 0;
}