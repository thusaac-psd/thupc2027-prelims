#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
const int N = 2e6 + 7;
int n;
vector <int> adj[N];
ll g[N], a[N], f[N], ans;

void Dfs(int u, int fa){
	ll mxf = 0, mx2f = 0, mxg = 0, mx2g = 0;
	for(int i = 0; i < adj[u].size(); ++i){
		int v = adj[u][i];
		if(v == fa) continue;
		Dfs(v, u);
		if(f[v] > mxf) mx2f = mxf, mxf = f[v];
		else if(f[v] > mx2f) mx2f = f[v];
		if(g[v] > mxg) mx2g = mxg, mxg = g[v];
		else if(g[v] > mx2g) mx2g = g[v];
	}
	a[u] += (mx2g - mx2f);
	if(a[u] > 0){
		mx2f = mx2f + a[u];
	}else if(a[u] < 0){
		a[u] = -a[u];
		mx2g = mx2g + a[u];
	}
	f[u] = mx2f; g[u] = mx2g;
	ans += g[u] + f[u];
	for(int i = 0; i < adj[u].size(); ++i){
		int v = adj[u][i];
		if(v == fa) continue;
		ans -= min(f[u], f[v]);
		ans -= min(g[u], g[v]);
	}
}

int main(){
	ios::sync_with_stdio(false);
	int T; cin >> T;
	while(T--){
		cin >> n; ans = 0;
		for(int i = 1; i <= n; ++i) adj[i].clear(),f[i]=g[i]=a[i]=0;
		for(int i = 1; i <= n; ++i){
			cin >> a[i];
		}
		for(int i = 1; i < n; ++i){
			int u, v; cin >> u >> v;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}
		Dfs(1, 0);
		cout << ans << "\n";
	}
	return 0;
}