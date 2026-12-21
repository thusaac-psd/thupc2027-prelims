#include <bits/stdc++.h>
#define ll long long
using namespace std;
int t,n,a[2000005];
ll s1[2000005],s2[2000005];
vector<int> e[2000005];
void dfs(int x,int fa){
	s1[x]=s1[fa],s2[x]=s2[fa];
	if(a[x]>a[fa]) s1[x]+=a[x]-a[fa];
	else s2[x]+=a[fa]-a[x];
	for(int v:e[x])
		if(v^fa)
			dfs(v,x);
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++) cin>>a[i],e[i].clear();
		for(int i=1,u,v;i<n;i++)
			cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
		ll res=0;for(int i=1;i<=n;i++)
			if(e[i].size()<=1){
				dfs(i,0);
				
				for(int j=1;j<=n;j++) res=max({res,s1[j],s2[j]});
				
				break;
			}cout<<res<<'\n';
//		cout<<res<<'\n';
	}
	return 0;
}
