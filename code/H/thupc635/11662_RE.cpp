#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
int a[N];
int x[N],y[N];
int dp[N];
int ans=0;
vector<int> G[N];
void dfs(int u,int fa)
{
	for(int v:G[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		int X=max(a[v],0ll)-max(0ll,a[u]);
		int Y=max(-a[v],0ll)-max(0ll,-a[u]);
		int xx=max(0ll,x[v]+max(X,Y));
		int yy=max(0ll,y[v]+min(X,Y));
		if(xx>=x[u])
		{
			y[u]=x[u];
			x[u]=xx;
		}
		else if(xx>y[u]) y[u]=xx;
		if(yy>=x[u])
		{
			y[u]=x[u];
			x[u]=yy;
		}
		else if(yy>y[u]) y[u]=yy;
	} 
}
signed main()
{
	cin.tie(0)->sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--)
	{
		int n;
		cin>>n;
		ans=0; 
		for(int i=1;i<=n;i++) x[i]=y[i]=0;
		for(int i=1;i<=n;i++) G[i].clear();
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u); 
		}
		dfs(1,0);
		cout<<abs(a[1])+x[1]+y[1]<<endl;
	} 
	return 0;
}
