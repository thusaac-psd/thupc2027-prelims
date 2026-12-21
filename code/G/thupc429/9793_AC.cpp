#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N=3e5+5;
int fa[N],sz[N];


struct qiqi
{
	int u,v,w;
};
qiqi e[N];

vector<int> g[N];
vector<int> rg[N];

bool fs[N],tq[N];

void bfs(int st,vector<int> adj[],bool vis[])
{
	queue<int> q;
	q.push(st);
	vis[st]=true;

	while(!q.empty())
	{
		int u=q.front();
		q.pop();

		for(int v:adj[u])
		{
			if(vis[v])
				continue;
			vis[v]=true;
			q.push(v);
		}
	}
}

int find(int x)
{
	if(fa[x]==x)
		return x;
	return fa[x]=find(fa[x]);
}
bool merge(int x,int y)
{
	int fx=find(x);
	int fy=find(y);
	if(fx==fy)
		return false;
	if(sz[fx]>sz[fy])
		swap(fx,fy);
	fa[fx]=fy;
	sz[fy]+=sz[fx];
	return true;
}

bool kamu(qiqi a,qiqi b)
{
	return a.w>b.w;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n,m;
	cin>>n>>m;

	for(int i=0;i<=n;i++)
	{
		fa[i]=i;
		sz[i]=1;
	}
	for(int i=1;i<=m;i++)
	{
		int u,v,w;
		cin>>u>>v>>w;
		e[i]={u,v,w};
		g[u].push_back(v);
		rg[v].push_back(u);
	}

	int s,l;
	cin>>s>>l;

	for(int i=1;i<=l;i++)
	{
		int t;
		cin>>t;
		rg[0].push_back(t);
		merge(0,t);
	}

	bfs(s,g,fs);
	bfs(0,rg,tq);


	sort(e+1,e+1+m,kamu);
	int ans=0;
	for(int i=1;i<=m;i++)
	{
		int u=e[i].u;
		int v=e[i].v;
		int w=e[i].w;

		if(!fs[u]||!tq[v])
			continue;
		if(!merge(u,v))
			ans+=w;
	}
	cout<<ans;


	return 0;
}