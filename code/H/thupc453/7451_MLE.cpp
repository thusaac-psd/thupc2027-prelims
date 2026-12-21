#include <bits/stdc++.h>

using namespace std;

#define endl '\n'

#define TRACE 1
#define tcout TRACE && cout

#define fst ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

#define int long long

const int P = 998244353;
const int Base = 3221225477;
const int INF = 0x3f3f3f3f3f3f3f3f;

const int N = 1e6 + 10, M = 2e6 + 10;
int a[M];

int q[M],fa[M],f[M],g[M];

int updata(int u,int x)
{
	if(x>=f[u])
	{
		g[u]=f[u];
		f[u]=x;
	}else if(g[u]<x)
	{
		g[u]=x;
	}
}

signed main()
{
	fst;
	int T;
	cin>>T;
	while(T--)
	{
		int n;
		cin>>n;
		vector<vector<int>> edge(n+1);
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			edge[i].clear();
			f[i]=g[i]=max(0LL,-a[i]);
		}
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		}

		int cnt=1;
		q[1]=1;
		fa[1]=0;
		for(int i=1;i<=cnt;i++)
		{
			int u=q[i];
			for(auto v:edge[u])
			{
				if(v==fa[u])continue;
				fa[v]=u;
				q[++cnt]=v;
			}
		}

		for(int i=cnt;i>=2;i--)
		{
			int v=q[i];
			int u=fa[v];
			int d=a[v]-a[u];
			int x=max(g[v],min(f[v],g[v]+abs(d)));
			int y=f[v]+g[v]-x;
			updata(u,x+max(0LL,d));
			updata(u,y+min(0LL,d));
		}
		int ans=a[1]+f[1]+g[1];
		cout<<ans<<"\n";
	}
	return 0;
}
