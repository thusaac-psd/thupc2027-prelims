#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=3e5+5;
ll n,m,s,l,f[2][N],q[N],vis[N];
bool in[N];
vector<pair<ll,ll>> g[N];
void init_vis(ll u)
{
	if(u==s)
	{
		vis[u]=1;
		return ;
	}
	else if(vis[u]) return ;
	vis[u]=-1;
	for(auto [v,w]:g[u])
	{
		init_vis(v);
		if(vis[v]==1) vis[u]=1;
	}
}
void dfs(ll u)
{
	if(vis[u]==2||!g[u].size()) return ;
	vis[u]=2,in[u]=true;
	ll maxn=0,sum=0;
	for(auto [v,w]:g[u]) if(vis[v]!=-1)
	{
		dfs(v);
		ll t=min(f[0][v],f[1][v]+w);
		sum+=t;
		if(!in[v]) maxn=max(maxn,t-f[1][v]);
	}
	f[0][u]=sum,f[1][u]=sum-maxn,in[u]=false;
}
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>m;
	for(ll u,v,w,i=1;i<=m;i++)
	{
		cin>>u>>v>>w;
		g[v].push_back({u,w});
	}
	cin>>s>>l;
	for(ll i=1;i<=l;i++) cin>>q[i],g[n+1].push_back({q[i],1e18});
	init_vis(n+1),memset(f[0],0x3f,sizeof(f[0])),dfs(n+1);
	cout<<f[1][n+1];
}