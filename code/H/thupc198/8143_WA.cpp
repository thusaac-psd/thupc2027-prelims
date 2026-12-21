#include<iostream>
#include<algorithm>
#include<vector>
#include<cmath>
using namespace std;
const int N=2e6+10;
vector<int> G[N];
vector<long long> v1,v2;
long long T,n,a[N],dp[N][2],ans;
void dfs(int u,int pre){
	if(G[u].size()==1 && u!=1){
		if(a[u]<0)dp[u][0]=-a[u];
		else dp[u][1]=a[u];
		return;
	}//0 加 1 减  
	for(auto i:G[u]){
		if(i==pre)continue;
		dfs(i,u);
	}
	v1.clear();v2.clear();
	for(auto i:G[u]){
		if(i==pre)continue;
		v1.push_back(dp[i][1]);
		v2.push_back(dp[i][0]);
	}
	sort(v1.begin(),v1.end());
	sort(v2.begin(),v2.end());
	long long len=v1.size(),on1=0,on2=0;//on1 - on2 + 
	for(int i=0;i<len;i++){
		if(i==len-1){
			if(i!=0)on1=v1[i]-v1[i-1];
			else on1=v1[i];		
		}
		if(i!=0)dp[u][1]+=v1[i]-v1[i-1];
		else dp[u][1]+=v1[i];
	}
	len=v2.size();
	for(int i=0;i<len;i++){
		if(i==len-1){
			if(i!=0)on2=v2[i]-v2[i-1];
			else on2=v2[i];			
		}
		if(i!=0)dp[u][0]+=v2[i]-v2[i-1];
		else dp[u][0]+=v2[i];
	}
	a[u]+=dp[u][0]-dp[u][1];
	if(a[u]<0){
		int g=min(-a[u],on1); 
		a[u]=min(0ll,a[u]+on1);
		ans+=g;
		dp[u][1]-=g;
	}
	else{
		int g=min(a[u],on2);
		a[u]=max(0ll,a[u]-on2);
		ans+=g;
		dp[u][0]-=g;
	} 
	if(a[u]<0)dp[u][0]+=-a[u];
	else dp[u][1]+=a[u];	
//	cout<<u<<' '<<dp[u][0]<<' '<<dp[u][1]<<'\n';
	return;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++)G[i].clear(),dp[i][0]=dp[i][1]=0;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(n==1){
			cout<<abs(a[n])<<'\n';
			continue;
		}
		dfs(1,1);
//		for(int i=1;i<=n;i++)cout<<a[i]<<' ';
//		cout<<'\n';
//		cout<<ans<<'\n';
		cout<<ans+dp[1][0]+dp[1][1]<<'\n';
	}
	return 0;
}