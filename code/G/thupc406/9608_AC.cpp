#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,s,k;
bool b[300005],can[300005];
struct node{
	int u,v,w;
}g[300005];
vector<int>e[300005],re[300005];
int fa[300005],sz[300005];
void init()
{
	for(int i=0;i<=n;i++)
		fa[i]=i,sz[i]=1;
}
int find(int x)
{
	if(fa[x]==x)
		return x;
	return fa[x]=find(fa[x]);
}
int merge(int u,int v)
{
	u=find(u);
	v=find(v);
	if(u==v)
		return 0;
	if(sz[u]<sz[v])
		swap(u,v);
	fa[v]=u;
	sz[u]+=sz[v];
	return 1;
}
bool cmp(node x,node y)
{
	return x.w>y.w;
}
signed main()
{
	scanf("%lld%lld",&n,&m);
	init();
	for(int i=1;i<=m;i++)
	{
		int u,v,w;
		scanf("%lld%lld%lld",&u,&v,&w);
		g[i].u=u;
		g[i].v=v;
		g[i].w=w;
		e[u].push_back(v);
		re[v].push_back(u); 
	}
	scanf("%lld%lld",&s,&k);
	b[s]=1;
	vector<int>now;
	now.push_back(s);
	for(int i=0;i<now.size();i++)
	{
		int u=now[i];
		for(auto v:e[u])
		{
			if(b[v])
				continue;
			b[v]=1;
			now.push_back(v);
		}
	}
	now.clear();
	for(int i=1;i<=k;i++)
	{
		int x;
		scanf("%lld",&x);
		can[x]=1;
		now.push_back(x);
		merge(0,x);
	}
	for(int i=0;i<now.size();i++)
	{
		int u=now[i];
		for(auto v:re[u])
		{
			if(can[v])
				continue;
			can[v]=1;
			now.push_back(v); 
		}
	}
	sort(g+1,g+1+m,cmp);
	int ans=0;
	for(int i=1;i<=m;i++)
	{
		int u=g[i].u;
		int v=g[i].v;
		if(!b[u]||(!can[v]))
			continue;
		if(!merge(u,v))
			ans+=g[i].w;
	}
	cout<<ans<<"\n";
	return 0; 
}