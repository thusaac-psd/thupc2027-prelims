#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int N = 3e5 + 5;
int fa[N],sz[N],x[N],y[N],w[N],q[N];
vector<int> ve[N],anti[N],id;
bool vis[N],can[N];
int get(int x){
	if(fa[x] == x) return x;
	return fa[x] = get(fa[x]);
}
bool merge(int u,int v){
	u = get(u);
	v = get(v);
	if(u == v) return 0;
	if(sz[u] < sz[v]) swap(u,v);
	fa[v] = u;
	sz[u] += sz[v];
	return 1;
}
void dfs(int now){
	vis[now] = 1;
	for(auto v : ve[now]){
		if(vis[v]) continue;
		dfs(v);
	}
}
void dfs2(int now){
	can[now] = 1;
	for(auto v : anti[now]){
		if(can[v]) continue;
		dfs2(v);
	}
}
bool cmp(int u,int v){return w[u] > w[v];}
void solve(){
	int n,m; cin >> n >> m;
	for(int i = 1;i <= m;i++){
		cin >> x[i] >> y[i] >> w[i];
		ve[x[i]].pb(y[i]);
		anti[y[i]].pb(x[i]);
	}
	int s,l; cin >> s >> l;
	for(int i = 1;i <= l;i++) cin >> q[i];
	dfs(s);
	for(int i = 1;i <= l;i++){
		if(!can[q[i]]) dfs2(q[i]);
	}
	for(int i = 1;i <= n + 1;i++){
		fa[i] = i;
		sz[i] = 1;
	}
	for(int i = 1;i <= l;i++){
		if(vis[q[i]]) merge(q[i],n + 1);
	}
	for(int i = 1;i <= m;i++){
		if(vis[x[i]] && can[y[i]]) id.pb(i);
	}
	sort(id.begin(),id.end(),cmp);
	int ans = 0;
	for(auto i : id){
		if(!merge(x[i],y[i])) ans += w[i];
	}
	cout << ans;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int tid,T = 1;
	while(T--) solve();
	return 0;
}