#include<bits/stdc++.h>
using namespace std;
long long dp[2000010][2],ans;
long long val[2000010];
vector<int>a[2000010];
void dfs(int i,int f){
	for(int j:a[i]){
		if(j!=f)dfs(j,i);
	}
	dp[i][0]=val[i],dp[i][1]=-val[i];
	for(int j:a[i]){
		if(j==f)continue;
		dp[i][0]=max(dp[i][0],dp[j][0]);
		dp[i][0]=max(dp[i][0],dp[j][1]+val[i]);
		dp[i][1]=max(dp[i][1],dp[j][1]);
		dp[i][1]=max(dp[i][1],dp[j][0]-val[i]);
	}
	long long p1=0,p2=0;
	for(int j:a[i]){
		if(j==f)continue;
		ans=max(ans,val[i]+dp[j][1]+p2);
		ans=max(ans,-val[i]+dp[j][0]+p1);
		ans=max(ans,dp[j][1]+p1);
		ans=max(ans,dp[j][0]+p2);
		p1=max(p1,dp[j][0]),p2=max(p2,dp[j][1]);
	}
//	cout<<i<<' '<<dp[i][0]<<' '<<dp[i][1]<<endl;
	ans=max(ans,val[i]);
	ans=max(ans,-val[i]);
}
signed main(){
	int t;
	scanf("%d",&t);
	while(t--){
		int n;
		scanf("%d",&n);
		for(int i=1;i<=n;i++)scanf("%lld",&val[i]);
		ans=0;
		for(int i=1;i<=n;i++)a[i].clear(),dp[i][0]=dp[i][1]=0;
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			a[u].push_back(v);
			a[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<endl;
	}
	return 0;
}