#include<bits/stdc++.h>
#define pow power
#define ll long long
#define ull unsigned long long
using namespace std;

const int N=2e6+5;
vector<int> edge[N];
ll p[N],q[N],f[N];
ll a[N];
ll TMPp[2],TMPq[2];
void dfs(int x,int fa)
{
	p[x]=q[x]=f[x]=0;
	for(int v:edge[x])
	{
		if(v==fa) continue;
		dfs(v,x);
		f[x]+=f[v];
	}
	TMPp[0]=TMPp[1]=0;
	TMPq[0]=TMPq[1]=0;
	for(int v:edge[x])
	{
		if(v==fa) continue;
		if(p[v]>TMPp[0]) TMPp[1]=TMPp[0],TMPp[0]=p[v];
		else if(p[v]>TMPp[1]) TMPp[1]=p[v];
	}
	for(int v:edge[x])
	{
		if(v==fa) continue;
		if(q[v]>TMPq[0]) TMPq[1]=TMPq[0],TMPq[0]=q[v];
		else if(q[v]>TMPq[1]) TMPq[1]=q[v];
	}
	p[x]=TMPp[1];q[x]=TMPq[1];
	p[x]+=max(0ll,-(a[x]+p[x]-q[x]));
	q[x]+=max(0ll,(a[x]+p[x]-q[x]));
	for(int v:edge[x])
	{
		if(v==fa) continue;
		f[x]+=max(0ll,p[v]-p[x]);
		f[x]+=max(0ll,q[v]-q[x]);
	}
}
int n;
void solve()
{
	// read(n);
	cin>>n;
	// for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) edge[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		// read(u);read(v); 
		cin>>u>>v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1,-1);
	cout<<f[1]+p[1]+q[1]<<endl;
	// writeln(f[1]+p[1]+q[1]);
}
int main()
{
	// freopen("tmp.in","r",stdin);
	// freopen("tmp.out","w",stdout);
	int T;
	cin>>T;
	while(T--) solve();
	cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
	return 0;
}