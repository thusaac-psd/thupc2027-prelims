#include<bits/stdc++.h>
#define int long long
using namespace std;
const int inf = -2e18;
int a[2000005],n,fa[2000005];
int t1[2000005],t2[2000005];
int ans;
vector <int> e[2000005];
void dfs(int now){
//	cout << now << '\n';
	for (auto v : e[now]) if (v != fa[now]){
		fa[v] = now;
		dfs(v);
//		cout << "  calc  " << now << "  -> " << v << '\n';
		int d = a[v] - a[now];
		int val = max({0ll,a[v],t1[v]}) - min(0ll,d);
		if (val > t1[now]) t2[now] = t1[now], t1[now] = val;
		else if (val > t2[now]) t2[now] = val;
		val = max({0ll,a[v],t2[v]}) - max(0ll,d);
		if (val > t1[now]) t2[now] = t1[now], t1[now] = val;
		else if (val > t2[now]) t2[now] = val;
	}
}
void solve(){
	cin >> n; ans = 0;
	for(int i = 1;i <= n;++i) e[i].clear(), t1[i] = t2[i] = inf;
	for (int i = 1;i <= n;++i) cin >> a[i];
	for (int i = 1;i < n;++i){
		int u,v; cin >> u>> v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	dfs(1);
	int p1 = max({0ll,a[1],t1[1]}) - min(0ll,a[1]),p2 = max({0ll,a[1],t2[1]}) - max(0ll,a[1]);
	cout << max(0ll,p1) +max(0ll,p2) << '\n';
}
signed main(){
	cin.tie(0) -> ios::sync_with_stdio(0);
	int T; cin >>T; while (T--) solve();
}

/*
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

1
4
0 1 1 1
1 2
1 3
1 4

*/