#include<bits/stdc++.h>
#define int long long

using namespace std;

const int N = 2e3 + 5;
vector<int> G[N];
vector<int> g[N];
int a[N],dist[N][N],dep[N],vis[N];
void build(int u,int fa) {
	dep[u] = dep[fa] + 1;
	for(auto v : G[u]) {
		if(v == fa) continue;
		build(v,u);
	}
}
void DFS(int d,int u,int fa,int dis) {
	for(auto v : G[u]) {
		if(v == fa) continue;
		dist[d][v] = dis + 1;
		dist[v][d] = dis + 1;
		DFS(d,v,u,dis + 1);
	}
}
int absl(int r) {
	return max(r,-r);
}
int ans,sum;
void dfs(int u) {
	for(auto v : g[u]) {
		sum ++;
		if(vis[v]) continue;
		vis[v] = 1;
		dfs(v);
	}
}
void solve() {
	int n,k,u,v;
	scanf("%lld%lld",&n,&k);
	for(int i = 1;i <= n;i ++) G[i].clear(),g[i].clear();
	for(int i = 1;i <= n;i ++) {
		for(int j = 1;j <= n;j ++) dist[i][j] = 0;
	}
	for(int i = 1;i < n;i ++){
		scanf("%lld%lld",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u); 
	} 
	for(int i = 1;i <= n;i ++) scanf("%lld",&a[i]);
	build(1,0);
	for(int i = 1;i <= n;i ++) DFS(i,i,0,0);
	
	for(int i = 1;i <= n;i ++) {
		for(int j = 1;j <= n;j ++) dist[i][j] += k;
	}
	
	for(int i = 1;i <= n;i ++) {
		for(int j = 1;j <= n;j ++) {
			if(i == j) continue;
			if(dep[i] > dep[j] || (dep[i] == dep[j] && i > j)) continue;
			if(absl(a[i] - a[j]) == dist[i][j]) {
				g[i].push_back(j);
			}
		}
	}
	ans = 0;
	for(int i = 1;i <= n;i ++) {
		dfs(i); 
		for(int j = 1;j <= n;j ++) vis[j] = 0;
		ans += sum;
		sum = 0;
	}
	printf("%lld\n",ans + n);
} 

signed main() {
	int T;
	scanf("%lld",&T);
	while(T --) solve();
	return 0;
}