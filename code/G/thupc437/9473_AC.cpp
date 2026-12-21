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
bool inQ[300005],vis1[300005],vis2[300005];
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
	for (auto x : Q) q.emplace(x), vis1[x] = 1;
	while (!q.empty()){
		int now = q.front();
		q.pop();
		for (auto v : g[now]) if (!vis1[v]){
			vis1[v] = 1;
			q.emplace(v);
		}
	}
	q.emplace(s); vis2[s] = 1;
	while (!q.empty()){
		int now = q.front();
		q.pop();
		for (auto v : e[now]) if (!vis2[v]){
			vis2[v] = 1;
			q.emplace(v);
		}
	}
	for (int i = 1;i <= n;++i) vis[i] = vis1[i] + vis2[i];
//	for(int i = 1;i <= n;++i) if (vis[i] == 2) cout << i << ' '; cout << '\n';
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