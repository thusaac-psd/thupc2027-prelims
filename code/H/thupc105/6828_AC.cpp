#include<bits/stdc++.h>
using namespace std;
#define int long long 
int n,v[2000010],dp[2000010][2],ans; 
vector<int>e[2000010]; 
inline void dfs(int x,int fa){
	int a=0,b=0;
	for(int i=0;i<e[x].size();i++){
		if(e[x][i]==fa) continue;
		dfs(e[x][i],x);
		if(dp[e[x][i]][0]>a) b=a,a=dp[e[x][i]][0];
		else if(dp[e[x][i]][0]>b) b=dp[e[x][i]][0];
		if(dp[e[x][i]][1]>a) b=a,a=dp[e[x][i]][1];
		else if(dp[e[x][i]][1]>b) b=dp[e[x][i]][1];
	}
	int p=max(0ll,v[x]),q=max(0ll,-v[x]);
	if(v[fa]>=0) p-=v[fa];else q+=v[fa];
	dp[x][0]=a+max(p,q),dp[x][1]=b+min(p,q);
	if(x==1) ans=abs(v[x])+a+b;
}
inline void solve(){
	cin>>n,ans=0;
	for(int i=1;i<=n;i++) cin>>v[i],dp[i][0]=dp[i][1]=0,e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<"\n";
} 
signed main() {
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--) solve();
	return 0;
}
//brave 76 
//code by MoCaRabbit 