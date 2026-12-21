#include<bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e18 + 5;
const int N = 2e6 + 5;
int n,a[N],f[N],g[N];
int ans; 
vector<int> G[N];
void DFS(int u,int fa) {
	int s1 = max(0ll,a[u]);
	int s2 = max(0ll,-a[u]);
	if(!fa) {
		ans += s1 + s2;
	} else {
		int t1 = max(0ll,a[fa]);
		int t2 = max(0ll,-a[fa]);
		ans += max(0ll,s1-t1);
		ans += max(0ll,s2-t2);
	}
	
	for(auto v : G[u]) {
		if(v == fa) continue;
		DFS(v,u);
	} 
}
void solve() {
	scanf("%lld",&n);
	for(int i = 1;i <= n;i ++) G[i].clear();
	for(int i = 1;i <= n;i ++) {
		scanf("%lld",&a[i]);
	}
	for(int i = 1;i < n;i ++) {
		int u,v;
		scanf("%lld%lld",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	ans = 0;
	DFS(1,0);
	printf("%lld\n",ans);
	return;
}
signed main() {
	int T;
	scanf("%lld",&T);
	while(T --) solve();
	return 0;
}