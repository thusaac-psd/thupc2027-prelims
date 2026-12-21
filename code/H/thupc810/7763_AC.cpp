#include<bits/stdc++.h>
using namespace std;
long long i,t,n,m,a[2000002],l[2000002],r[2000002],u,v;
vector<long long>g[2000002];
void dfs(long long x,long long y)
{
	l[x]=max(0ll,a[x]);
	r[x]=max(0ll,a[x]);
	for(long long i:g[x])
	if(i!=y)
	{
		dfs(i,x);
		if(l[i]+max(0ll,a[x]-a[i])>l[x])
		{
			r[x]=l[x];
			l[x]=l[i]+max(0ll,a[x]-a[i]);
		}
		else r[x]=max(r[x],l[i]+max(0ll,a[x]-a[i]));
		r[x]=max(r[x],r[i]+min(0ll,a[x]-a[i]));
	}
}
int main()
{
	cin>>t;
	while(t--)
	{
		cin>>n;
		for(i=1;i<=n;i=i+1)
		{
			cin>>a[i];
			g[i].clear();
		}
		for(i=1;i<n;i=i+1)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<l[1]+r[1]-a[1]<<"\n";
	}
	return 0;
}