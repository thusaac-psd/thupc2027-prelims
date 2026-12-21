#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, m;
struct edges {
	int u, v, w, id;
} e[300005];
bool cmp(edges x, edges y) {
	return x.w > y.w;
}
int s, l, ed[300005], fa[300005];
int ced[300005];
vector <edges> to[300005];
int tags[300005], taged[300005];
queue <int> q;
int findfa(int u) {
	return (fa[u] == u) ? u : fa[u] = findfa(fa[u]);
}
signed main() {
	cin >> n >> m;
	for(int i = 1; i <= m; ++i) {
		cin >> e[i].u >> e[i].v >> e[i].w;
		e[i].id = i;
		to[e[i].u].push_back(e[i]);
	}
	cin >> s >> l;
	for(int i = 1; i <= l; ++i) {
		cin >> ed[i];
		ced[ed[i]] = 1;
	}
	q.push(s);
	while(!q.empty()) {
		int u = q.front(); q.pop();
		for(int i = 0; i < to[u].size(); ++i) {
			if(tags[to[u][i].id]) {
				continue;
			}
			tags[to[u][i].id] = 1;
			q.push(to[u][i].v);
		}
	}
	for(int i = 1; i <= n; ++i) {
		to[i].clear();
	}
	for(int i = 1; i <= m; ++i) {
		to[e[i].v].push_back((edges) {e[i].v, e[i].u, e[i].w, e[i].id});
	}
	for(int i = 1; i <= l; ++i) {
		q.push(ed[i]);
	}
	while(!q.empty()) {
		int u = q.front(); q.pop();
		for(int i = 0; i < to[u].size(); ++i) {
			if(taged[to[u][i].id]) {
				continue;
			}
			taged[to[u][i].id] = 1;
			q.push(to[u][i].v);
		}
	}
	sort(e + 1, e + m + 1, cmp);
	int sum = 0;
	for(int i = 1; i <= n + 1; ++i) {
		fa[i] = i;
	}
	for(int i = 1; i <= m; ++i) {
		if(tags[e[i].id] && taged[e[i].id]) {
			if(ced[e[i].u]) e[i].u = n + 1;
			if(ced[e[i].v]) e[i].v = n + 1;
			int fu = findfa(e[i].u), fv = findfa(e[i].v);
			if(fu == fv) sum += e[i].w;
			else fa[fu] = fv;
		}
	}
	cout << sum;
} 