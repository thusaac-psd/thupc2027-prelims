#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 2e6 + 10;
int T, n, a[N];
ll f[N], g[N], h[N];
vector<int> G[N];
void dfs(int u, int fno){
	// need
	f[u] = g[u] = h[u] = 0;
	if (G[u].size() - (fno != 0) == 0){
		return f[u] = abs(a[u]), g[u] = max(a[u], 0), h[u] = max(- a[u], 0), void();
	}
//	vector<ll> _g, _h;
	ll mg = 0, mh = 0, seg = 0, seh = 0, sg = 0, sh = 0;
	for (int v : G[u]){
		if (v == fno) continue;
		dfs(v, u), f[u] += f[v];
		sg += g[v], sh += h[v];
		if (g[v] > mg) seg = mg, mg = g[v];
		else seg = max(seg, g[v]);
		if (h[v] > mh) seh = mh, mh = h[v];
		else seh = max(seh, h[v]);
	}
	f[u] -= sg + sh - mg - mh, g[u] = seg, h[u] = seh;
	ll rg = mg - seg, rh = mh - seh;
	if (g[u] - h[u] <= a[u]){
		f[u] += max(a[u] - g[u] + h[u] - rg, 0ll), g[u] = h[u] + a[u];
	}else{
		f[u] += max(g[u] - h[u] - a[u] - rh, 0ll), h[u] = g[u] - a[u];
	}
} 
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> T;
	while (T --> 0){
		cin >> n;
		for (int i = 1; i <= n; cin >> a[i ++] ) ;
		for (int i = 1, u, v; i < n; i++){
			cin >> u >> v, G[u].push_back(v), G[v].push_back(u);
		}
		dfs(1, 0), cout << f[1] << '\n' ;
		for (int i = 1; i <= n; G[i ++].clear() ) ;
	}
	return 0;
}