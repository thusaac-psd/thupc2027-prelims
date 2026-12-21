#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=2e6+10;
int n;
vector<int>edge[maxn];
ll a[maxn],f[maxn],g[maxn];
inline void dfs(int u,int dad){
	f[u]=g[u]=max(0ll,a[u]);
	for(int v:edge[u]){
		if(v==dad) continue;
		dfs(v,u);
		if(a[u]>a[v]){
			ll tmp=f[v]+a[u]-a[v];
			if(tmp>f[u]) g[u]=f[u],f[u]=tmp;
			else if(tmp>g[u]) g[u]=tmp;
			tmp=g[v];
			if(tmp>f[u]) g[u]=f[u],f[u]=tmp;
			else if(tmp>g[u]) g[u]=tmp;
		}
		else{
			ll tmp=g[v]+a[u]-a[v];
			if(tmp>f[u]) g[u]=f[u],f[u]=tmp;
			else if(tmp>g[u]) g[u]=tmp;
			tmp=f[v];
			if(tmp>f[u]) g[u]=f[u],f[u]=tmp;
			else if(tmp>g[u]) g[u]=tmp;
		}
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T;cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			edge[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		} 
		dfs(1,0); 
		cout<<f[1]+g[1]-a[1]<<"\n";
	}
	return 0;
}
