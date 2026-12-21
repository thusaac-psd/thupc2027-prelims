#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2000005;
int n, a[N], b[N], id[N];
vector <int> e[N];
int slv(){
	iota(id + 1, id + n + 1, 1);
	sort(id + 1, id + n + 1, [](int x, int y){ return b[x] > b[y];});
	int ans = 0; 
	for(int o = 1; o <= n; o++){
		int i = id[o];
		if(e[i].size() <= 1) continue;
		sort(e[i].begin(), e[i].end(), [](int x, int y){ return b[x] > b[y];});
		int w = max(b[e[i][1]] - b[i], 0ll);
		ans += w, b[i] += w;
	} 
	for(int i = 1; i <= n; i++){
		ans += b[i];
		for(int j: e[i]) if(j < i) ans -= min(b[i], b[j]);
	}
	return ans;
}
signed main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int T; cin >> T;
	while(T--){
		cin >> n;
		for(int i = 1; i <= n; i++) cin >> a[i], e[i].clear();
		for(int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
		for(int i = 1; i <= n; i++) b[i] = max(a[i], 0ll); 
		int ans = slv();
		for(int i = 1; i <= n; i++) b[i] = max(-a[i], 0ll);
		cout << slv() + ans << '\n';
	}
	return 0;
}