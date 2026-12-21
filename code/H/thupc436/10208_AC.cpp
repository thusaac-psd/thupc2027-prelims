#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int N = 2e6 + 5;
vector<int> ve[N],od;
int a[N],mx1[N],mx2[N],fa[N];
void dfs(int now,int root){
	od.pb(now);
	fa[now] = root;
	for(auto v : ve[now]){
		if(v == root) continue;
		dfs(v,now);
	}
}
void solve(){
	od.clear();
	int n; cin >> n;
	for(int i = 1;i <= n;i++){
		ve[i].clear();
		mx1[i] = mx2[i] = 0;
	}
	for(int i = 1;i <= n;i++) cin >> a[i];
	for(int i = 1;i < n;i++){
		int u,v; cin >> u >> v;
		ve[u].pb(v);
		ve[v].pb(u);
	}
	dfs(1,-1);
	int r1 = 0,r2 = 0;
	reverse(od.begin(),od.end());
	for(auto v : od){
		int p1 = 0,p2 = 0;
		for(auto u : ve[v]){
			if(u == fa[v]) continue;
			int x = mx1[u],y = mx2[u];
			if(y >= p1){
				p2 = max(p1,x);
				p1 = y;
			}else if(y > p2) p2 = y;
		}
		if(fa[v] == -1){
			r1 = p1;
			r2 = p2;
		}else{
			int au = a[fa[v]],av = a[v];
			int pu = max(0LL,au),pv = max(0LL,av);
			int uu = max(0LL,-au),vv = max(0LL,-av);
			int d1 = pu - pv,d2 = uu - vv;
			int L = min(d1,d2),R = max(d1,d2);
			int x = max(0LL,p2 - R),y = max(0LL,p1 - L);
			mx1[v] = x;
			mx2[v] = y;
		}
	}
	cout << llabs(a[1]) + r1 + r2 << "\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int tid,T = 1; cin >> T;
	while(T--) solve();
	return 0;
}