#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("Ofast")
using namespace std;
vector<int> e[300005],g[300005];
int n,m;
struct edge
{
	int u,v,w;
	bool operator < (const edge a) const
	{
		return w>a.w;
	}
}a[300005];
bool f1[300005],f2[300005];
int p[300005];
struct union_find
{
	int fa[300005];
	void init(int n){for(int i=1;i<=n;i++)fa[i]=i;}
	int root(int x){return (fa[x]==x?x:fa[x]=root(fa[x]));}
	void merge(int u,int v){u=root(u),v=root(v);fa[u]=v;}
}uf;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>a[i].u>>a[i].v>>a[i].w;
		e[a[i].u].push_back(a[i].v);
		g[a[i].v].push_back(a[i].u);
	}
	int s,k;
	cin>>s>>k;
	queue<int> q;
	q.push(s);
	f1[s]=1;
	while(!q.empty())
	{
		int x=q.front();
		for(int y:e[x])
			if(!f1[y])
				f1[y]=1,q.push(y);
		q.pop();
	}
	for(int i=1;i<=k;i++)
	{
		int x;
		cin>>x;
		p[i]=x;
		q.push(x);
		f2[x]=1;
	}
	while(!q.empty())
	{
		int x=q.front();
		for(int y:g[x])
			if(!f2[y])
				f2[y]=1,q.push(y);
		q.pop();
	}
	uf.init(n);
	for(int i=2;i<=k;i++)
		uf.merge(p[i],p[i-1]);
	sort(a+1,a+m+1);
	int ans=0;
	for(int i=1;i<=m;i++)
	{
		if(!f1[a[i].u]||!f2[a[i].v])
			continue;
		if(uf.root(a[i].u)!=uf.root(a[i].v))
			uf.merge(a[i].u,a[i].v);
		else
			ans+=a[i].w;
	}
	cout<<ans<<"\n";
}