#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5;
int n,a[N],dp[N],ans;
vector<int>g[N];
void dfs(int now,int fa){
	dp[now]=a[now];
	for(int nx:g[now]){
		if(nx==fa)continue;
		dfs(nx,now);
		if(!dp[now]){dp[now]=dp[nx];ans+=llabs(dp[nx]);}
		else if(dp[now]*dp[nx]>0){
			if(llabs(dp[now])<llabs(dp[nx]))dp[now]=dp[nx];
		}else if(dp[now]*dp[nx]<0)ans+=llabs(dp[nx]);
	}return;
}
inline void solve(){
	cin>>n;for(int i=1;i<=n;++i){cin>>a[i];g[i].clear();}
	for(int i=1;i<n;++i){int u,v;cin>>u>>v;g[u].push_back(v);g[v].push_back(u);}
	ans=0;dfs(1,0);ans+=llabs(dp[1]);cout<<ans<<"\n";
}
signed main(void){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int _;cin>>_;
	while(_--)solve();
	return 0;
}
/*
1->2->3
a=[1,-2,1]
*/