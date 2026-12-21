#include<bits/stdc++.h>
#define int long long
using namespace std;

struct Edges{ int u,v,w; };
struct DSU{
	vector <int> fa;
	DSU(int n) : fa(n + 5,0){
		iota(fa.begin(),fa.end(),0);
	}
	int find(int x){
		return fa[x] == x ? x : fa[x] = find(fa[x]);
	}
	bool merge(int u,int v){
		u = find(u), v = find(v);
		if (u == v) return 0;
		fa[u] = v;
		return 1;
	}
	// 不管了反正有 log
};
int n,m,s,qcnt,vis[300005];
bool inQ[300005];
vector <int> Q;
vector <int> e[300005],g[300005];

signed main(){
	cin >> n >>m;
	vector <Edges> edges,E;
	for (int i = 1;i <= m;++i){
		int u,v,w; cin >> u>> v >> w;
		edges.push_back({u,v,w});
		e[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	cin >> s >> qcnt;
	Q.assign(qcnt,0); for (auto &x : Q) cin >> x, inQ[x] = 1;
	queue <int> q;
	for (auto x : Q) q.emplace(x), ++vis[x];
	while (!q.empty()){
		int now = q.front();
		q.pop();
		for (auto v : g[now]) if (!vis[v]){
			++vis[v];
			q.emplace(v);
		}
	}
	q.emplace(s); ++vis[s];
	while (!q.empty()){
		int now = q.front();
		q.pop();
		for (auto v : e[now]) if (vis[v] < 2){
			++vis[v];
			q.emplace(v);
		}
	}
	int total = 0;
	for (auto [u,v,w] : edges) if (vis[u] == 2 && vis[v] == 2){
		u = (inQ[u] ? n + 1 : u), v = (inQ[v] ? n + 1 : v);
		E.push_back({u,v,w});
		total += w;
	}
	sort(E.begin(),E.end(),[](auto a,auto b){
		return a.w > b.w;
	});
	DSU dsu(n + 1);
	for (auto [u,v,w] : E) if (dsu.merge(u,v)) total -= w;
	cout << total;
}