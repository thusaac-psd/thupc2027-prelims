#include<bits/stdc++.h>
using namespace std;
vector<int> G[2000001];
int n;
long long a[2000001];
pair<long long,long long> dp[2000001];
void upd(pair<long long,long long> &x,long long y){
	if(y>x.first){
		x.second=x.first,x.first=y;
	} else if(y>x.second){
		x.second=y;
	}
}
void dfs(int u,int fa){
	dp[u]={max(0ll,a[u]),max(0ll,a[u])};
	for(auto &v:G[u]){
		if(v==fa)	continue;
		dfs(v,u);
		upd(dp[u],dp[v].first);
		upd(dp[u],dp[v].second);
	}
	dp[u]={dp[u].first-min(0ll,a[u]-a[fa]),dp[u].second-max(0ll,a[u]-a[fa])};
	
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	int T;
	cin >> T;
	while(T--){
		cin >> n;
		for(int i=1;i<=n;i++){
			G[i].clear();
			cin >> a[i];
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		cout << max(0ll,dp[1].first)+max(0ll,dp[1].second) << '\n';
	}
	return 0;
}