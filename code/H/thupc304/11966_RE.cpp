#include<bits/stdc++.h>
#define int long long
using namespace std;
const int yry=2e5+5;
int add[yry],del[yry],ans,a[yry];
vector<int>g[yry];
void dfs(int u,int fa)
{
	int t1=0,t2=0; 
	vector<int>v1,v2;
	for(int v:g[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		ans-=add[v],ans-=del[v];
		for(int x:{add[v],del[v]})
		{
			if(x>t1)t2=t1,t1=x;
			else if(x>t2)t2=x; 
		}
	}
	int pp=fa?max(a[fa],0ll):0;
	int nn=fa?max(-a[fa],0ll):0;
	int aa=max(a[u],0ll)-pp;
	int bb=max(-a[u],0ll)-nn;
	int hi=max(aa,bb),lo=min(aa,bb);
	add[u]=max(0ll,t2+lo);
	del[u]=max(0ll,t1+hi);
	ans+=add[u]+del[u];
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--)
	{
		ans=0;
		int n;cin>>n;
		for(int i=1;i<=n;i++)cin>>a[i],g[i].clear(),add[i]=del[i]=0;
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}