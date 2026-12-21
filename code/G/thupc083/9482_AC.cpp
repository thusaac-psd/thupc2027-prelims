#include <bits/stdc++.h>
#define int long long
using namespace std;

#define FOR(x, y, z) for(int (x) = (y); (x) <= (z); (x)++)
#define ROF(x, y, z) for(int (x) = (y); (x) >= (z); (x)--)
#define mp make_pair
#define pb push_back

const int N = 3e5 + 10;
int n, m, vis[N], can[N], s, l;
vector<int> g[N], G[N];

namespace dsu{
	int fa[N];
	void init(int n){
		iota(fa + 1, fa + 1 + n, 1);
		return ;
	}
	int find(int x){return fa[x] == x ? x : fa[x] = find(fa[x]);}
	bool merge(int x, int y){
		x = find(x), y = find(y);
		if(x == y) return 0;
		fa[x] = y;
		return 1;
	}
}

struct edge{
	int x, y, z;
	edge () : x(0), y(0), z(0) {}
	edge (int x, int y, int z) : x(x), y(y), z(z) {}
};
vector<edge> vec, a;

void dfs(int u){
	if(vis[u]) return ; vis[u] = 1;
	for(int v : g[u])
		dfs(v);
	return ;
}
void dfs2(int u){
	if(can[u]) return ; can[u] = 1;
	for(int v : G[u])
		dfs2(v);
	return ;
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);

	cin >> n >> m;
	FOR(i, 1, m){
		int x, y, z;
		cin >> x >> y >> z;
		vec.pb(edge(x, y, z));
		g[x].pb(y);
		G[y].pb(x);
	}

	cin >> s >> l;
	dfs(s);
	vector<int> q(l);
	for(auto &i : q){
		cin >> i, dfs2(i);
	}

	for(auto i : vec) if(vis[i.x] && can[i.y]) a.pb(i);
	sort(a.begin(), a.end(), [](edge a, edge b){return a.z > b.z;});

	int T = n + 1;
	dsu::init(n + 1);
	for(auto i : q) dsu::merge(i, T);
	int ans = 0;
	for(auto i : a){
		if(!dsu::merge(i.x, i.y)) ans += i.z;
	}
	cout << ans << "\n";
	return 0;
}