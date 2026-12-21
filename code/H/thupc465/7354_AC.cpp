#include<bits/stdc++.h>
#define maxn 2000010
#define int long long
#define fup(i,l,r) for(int i=l;i<=r;i++)
#define fdn(i,l,r) for(int i=r;i>=l;i--)
using namespace std;

int n,mx[maxn],sx[maxn],a[maxn];
vector<int> g[maxn];

void upd(int u,int x)
{
	if(x>mx[u])
	{
		sx[u]=mx[u];
		mx[u]=x;
	}
	else
	{
		sx[u]=max(sx[u],x);
	}
}
void dfs(int u,int fa)
{
	mx[u]=sx[u]=max(0ll,a[u]);
	for(int v:g[u]) if(v!=fa) 
	{
		dfs(v,u);
		int d=a[v]-a[u];
		upd(u,mx[v]-min(0ll,d));
		upd(u,sx[v]-max(0ll,d));
	}
}

void solve()
{
	cin>>n;
	fup(i,1,n) g[i].clear(),mx[i]=sx[i]=0;
	fup(i,1,n) cin>>a[i];
	fup(o,1,n-1)
	{
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	
	dfs(1,-1);
	
	cout<<mx[1]+sx[1]-a[1]<<endl;
}

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); 
	int T; cin>>T;
	while(T--)
	{
		solve();
	}
	
	return 0;
}
/*
7
1
3
3
2 1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4
*/