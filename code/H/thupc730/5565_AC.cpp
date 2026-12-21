#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 2e6+5;
int n,a[N];
int head[N],nxt[N<<1],to[N<<1],cnt;
void add(int u,int v){nxt[++cnt] = head[u],to[cnt] = v,head[u] = cnt;}
ll ans;
ll dfs(int u,int f){
	ll d = llabs((ll)a[u]);
	ans = max(ans,d*2);
	for(int e = head[u],v;e;e = nxt[e]){
		v = to[e];
		if(v==f) continue;
		ll val = dfs(v,u)+llabs((ll)a[u]-a[v]);
		ans = max(ans,d+val);
		if(val>d) d = val;
	}
	return d;
}
void init(){
	cnt = ans = 0;
	for(int i = 1;i<=n;i++) head[i] = 0;
}
void solve(){
	cin >> n;
	init();
	for(int i = 1;i<=n;i++) cin >> a[i];
	for(int i = 1,u,v;i<n;i++){
		cin >> u >> v;
		add(u,v),add(v,u);
	}
	dfs(1,0);
	cout << ans/2 << '\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}