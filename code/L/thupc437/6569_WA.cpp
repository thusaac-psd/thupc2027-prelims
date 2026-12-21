#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod = 1e9 + 7;
ll qp2[2005];
int dis[2005][2005],tdis[2005][2005],cid[2005];
int n,k,ta[2005],a[2005],idt[2005],ord[2005],tag[2005];
bool vis[2005];
bitset <2005> g[2005],pre[2005];
vector <int> e[2005];
// 去你的写假了草草草草草草草
struct DSU{
	vector <int> fa,sz;
	DSU(int n) : fa(n + 5,0), sz(n + 5,1){
		iota(fa.begin(),fa.end(),0);
	}
	int find(int x){ return fa[x] == x ? x : fa[x] = find(fa[x]); }
	void merge(int u,int v){
		u = find(u), v = find(v);
		if (u == v) return ;
		if (sz[u] < sz[v]) swap(u,v);
		sz[u] += sz[v];
		fa[v] = u;
	}
};
void solve(){
	cin >> n >> k;
	for (int i = 1;i <= n;++i) e[i].clear(), g[i].reset(), pre[i].reset();
	pre[0].reset();
	for (int i = 1;i <n;++i){
		int u,v; cin >> u>> v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	for (int i = 1;i <= n;++i) cin >> ta[i];
	for (int i = 1;i <= n;++i){
		memset(vis,0,sizeof(bool) * (n + 1));
		queue <pair <int,int> > q;
		q.emplace(i,0);
		vis[i] = 1;
		tdis[i][i] = 0;
		while (!q.empty()){
			auto [now,d] = q.front(); q.pop();
			for (auto v : e[now]) if (!vis[v]){
				tdis[i][v] = d + 1;
				q.emplace(v,d + 1);
				vis[v] = 1;
			}
		}
	}
	iota(idt + 1,idt + n + 1,1);
	sort(idt + 1,idt + n + 1,[](int x,int y){
		return ta[x] == ta[y] ? x < y : ta[x] < ta[y];
	});
	for (int i = 1;i <= n;++i) ord[idt[i]] = i;
	for (int i = 1;i <= n;++i) a[i] = ta[idt[i]];
	for (int i = 1;i <= n;++i) for (int j = 1;j <= n;++j)
		dis[i][j] = tdis[idt[i]][idt[j]];
	int ecnt = 0;
	for (int i = 1;i <= n;++i) for (int j = i + 1;j <= n;++j) if (abs(a[i] - a[j]) == dis[i][j] + k){
		g[i].set(j); g[j].set(i);
		++ecnt;
	}
	if (k > 0 || ((-k) & 1)){
		cout << ecnt + n << '\n';
		return ;
	}
	for (int i = 1;i <= n;++i){
		pre[i] = pre[i - 1];
		pre[i].set(i);
	}
	DSU dsu(n);
	for (int i = 1;i <= n;++i) for (int j = i + 1;j <= n;++j) if (a[i] == a[j] && !g[i].test(j))
		dsu.merge(i,j);
	int num = 0;
	for (int i = 1;i <= n;++i) cid[i] = -1;
	for (int i = 1;i <= n;++i) if (dsu.find(i) == i && dsu.sz[i] >= 2)
		cid[i] = ++num;
	for (int i = 1;i <= n;++i){
		int root = dsu.find(i);
		if (cid[root] != -1) cid[i] = cid[root];
	}
	ll ans = n;
	vector <int> v;
	for (int i = 1;i <= n;++i) for (int j = i + 1;j <= n;++j) if (g[i].test(j)){
		bitset <2005> S = g[i] & g[j] & (pre[j - 1] ^ pre[i]);
		int cnt = S.count();
		if (cnt == 0){
			(ans += 1) %= mod;
			continue;
		}
		if (cnt == 1){
			(ans += 2) %= mod;
			continue;
		}
		if (k == 0){
			ans += qp2[cnt];
			ans %= mod;
			continue;
		}
		v.clear();
		for (int u = S._Find_first();u <= n;u = S._Find_next(u)){
			int id = cid[u];
			if (id != -1){
				if (!tag[id]) v.emplace_back(id);
				++tag[id];
			}
		}
		ll res = 1;
		for (auto id : v){
			int sz = tag[id];
			tag[id] = 0;
			if (sz >= 2) (res *= (sz + 1)) %= mod, cnt -= sz;
		}
		(res *= qp2[cnt]) %= mod;
		(ans += res) %= mod;
	}
	cout << ans << '\n';
}

signed main(){
	cin.tie(0) -> ios::sync_with_stdio(0);
	qp2[0] = 1;
	for (int i = 1;i <= 2000;++i) qp2[i] = qp2[i - 1] * 2ll % mod;
	int T; cin >>T;
	while (T--) solve();
}
/*
给存在关系的点对相当于连边
就变成了局部完全图个数数数
刻画一下
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0


1
3 0
1 2
2 3
1 2 3
*/