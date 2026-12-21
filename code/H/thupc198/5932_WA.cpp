#include<iostream>
#include<algorithm>
#include<vector>
#include<cmath>
using namespace std;
const int N=2e6+10;
vector<int> G[N];
vector<int> v1,v2;
long long T,n,a[N],dp[N];
void dfs(int u,int pre){
	if(G[u].size()==1 && u!=1){
		dp[u]=abs(a[u]);
		return;
	}
	for(auto i:G[u]){
		if(i==pre)continue;
		dfs(i,u);
		dp[u]+=dp[i];
	}
	v1.clear();v2.clear();
	for(auto i:G[u]){
		if(i==pre)continue;
		if(a[i]>0)v1.push_back(a[i]);
		else v2.push_back(-a[i]);
	}
	sort(v1.begin(),v1.end());
	sort(v2.begin(),v2.end());
	int len=v1.size(),k1=0,k2=0,kk1=0,kk2=0;//k1 正 k2 负 
	for(int i=0;i<len;i++){
		if(i!=0)dp[u]-=v1[i-1],k1=v1[i-1];
	}
	if(len>=2)kk1=v1[len-1]-v1[len-2];
	else if(len>0)kk1=v1[len-1];
	len=v2.size();
	for(int i=0;i<len;i++){
		if(i!=0)dp[u]-=v2[i-1],k2=v2[i-1];
	}
	if(len>=2)kk2=v2[len-1]-v2[len-2];
	else if(len>0)kk2=v2[len-1];
	a[u]+=k1-k2;
//	cout<<u<<' '<<k1<<' '<<k2<<' '<<kk1<<' '<<kk2<<'\n';
	if(a[u]>0)dp[u]+=max(a[u]-kk1,0ll);
	else dp[u]+=abs(min(a[u]+kk2,0ll));
	return;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)G[i].clear(),dp[i]=0;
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
		cout<<dp[1]<<'\n';
	}
	return 0;
}