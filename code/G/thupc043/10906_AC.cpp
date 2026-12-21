#include<bits/stdc++.h>
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define pii pair<int, int>
#define ll long long
using namespace std;
pair<int, pii> ed[300005];
bool gd[300005];
vector<int> g[300005], g2[300005];
int s, l;
vector<int> t;
int usd[300005];
int fa[300005];
void bfs(queue<int> &q, int o) {
	while(!q.empty()) {
		int u = q.front(); q.pop();
		if(o == 1) {
			for(auto v : g[u])
				if(!usd[v]) {
					usd[v] |= o;
					q.push(v);
				}
		}
		else {
			for(auto v : g2[u])
				if(!(usd[v] & 2)) {
					usd[v] |= o;
					q.push(v);
				}
		}
	}
}
int fnd(int x) {
	return x == fa[x] ? x : fa[x] = fnd(fa[x]);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i++) {
		cin >> ed[i].se.fi >> ed[i].se.se >> ed[i].fi;
		g[ed[i].se.fi].pb(ed[i].se.se);
		g2[ed[i].se.se].pb(ed[i].se.fi);
	}
	cin >> s >> l;
	for(int i = 1; i <= l; i++) {
		int x; cin >> x; t.pb(x);
	}
	queue<int> q; 
	usd[s] = 1; q.push(s);
	bfs(q, 1);
	for(auto x : t) {
		usd[x] |= 2;
		q.push(x);
	}
	bfs(q, 2);
	for(int i = 1; i <= m; i++) {
		if(usd[ed[i].se.fi] != 3 || usd[ed[i].se.se] != 3) {
			ed[i].fi = 1e9 + 7;
		}
	}
	for(int i = 1; i <= n; i++)
		fa[i] = i;
	for(auto x : t)
		fa[x] = t[0];
	sort(ed + 1, ed + m + 1);
	reverse(ed + 1, ed + m + 1);
	ll cst = 0;
	for(int i = 1; i <= m; i++) {
		if(ed[i].fi == 1e9 + 7)
			continue;
		int u = fnd(ed[i].se.fi), v = fnd(ed[i].se.se);
		if(u == v) {
			cst += ed[i].fi;
		}
		else {
			fa[u] = v;
		}
	}
	cout << cst << endl;
	return 0;
}
