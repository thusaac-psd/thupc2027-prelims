#include <bits/stdc++.h>
using namespace std;
#define int long long
int T, n, a[2000005];
int hd[2000005], to[4000005], nxt[4000005], ecnt;
void addedge(int u, int v) {
	to[++ecnt] = v;
	nxt[ecnt] = hd[u];
	hd[u] = ecnt;
}
pair <int, int> dfs(int u, int fa) {
	int maxx = max(-a[u], 0ll), cmax = max(-a[u], 0ll); 
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == fa) {
			continue;
		}
		pair <int, int> ret = dfs(v, u);
		if(ret.first >= maxx) {
			cmax = maxx;
			maxx = ret.first;
		}
		else if(ret.first > cmax) {
			cmax = ret.first;
		}
		if(ret.second >= maxx) {
			cmax = maxx;
			maxx = ret.second;
		}
		else if(ret.second > cmax) {
			cmax = ret.second;
		}
	}
	int d = a[u] - a[fa];
	// min((maxx-c_v)_ + (cmax-c_v)_ + (c_v-c_u)_ + (c_v-c_u+d)_) c_v>=cmax 
	// = (maxx-min(c_u,c_u-d))_ + (cmax-max(c_u,c_u-d))_
	// = (maxx-min(0,-d)-c_u)_ + (cmax-max(0,-d)-c_u)_
	return make_pair(maxx - min(0ll, -d), cmax - max(0ll, -d));
}
signed main() {
	ios :: sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> T;
	while(T--) {
		cin >> n;
		ecnt = 0;
		for(int i = 1; i <= n; ++i) hd[i] = 0; 
		for(int i = 1; i <= n; ++i) cin >> a[i];
		for(int i = 1, u, v; i <= n - 1; ++i) {
			cin >> u >> v;
			addedge(u, v);
			addedge(v, u);
		}
		pair <int, int> ans = dfs(1, 0);
		cout << ans.first + ans.second << '\n'; 
	}
	return 0;
} 