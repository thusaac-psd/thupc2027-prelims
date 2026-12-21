//Author: Kevin
#include<bits/stdc++.h>
//#pragma GCC optimize("O2")
using namespace std;
#define pb emplace_back
#define mp make_pair
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
#define srt(x) sort(ALL(x))
#define rev(x) reverse(ALL(x))
#define rsrt(x) sort(rALL(x))
#define sz(x) (int)(x.size())
#define inf 0x3f3f3f3f
#define lb(v,x) (int)(lower_bound(ALL(v),x)-v.begin())
#define ub(v,x) (int)(upper_bound(ALL(v),x)-v.begin())
#define uni(v) v.resize(unique(ALL(v))-v.begin())
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
using i128=__int128_t;
void die(string S){puts(S.c_str());exit(0);}
ll a[2002000];
vector<int> G[2002000];
int n;
ll f[2002000],g[2002000];
void dfs1(int u,int fa)
{
	f[u]=0;
	for(auto v:G[u])
		if(v!=fa)
		{
			dfs1(v,u);
			f[u]=max(f[u],f[v]+abs(a[u]-a[v]));
		}
	f[u]=max(f[u],abs(a[u]));
}
void dfs2(int u,int fa)
{
	ll mx1=g[u],mx2=0;
	for(auto v:G[u])
		if(v!=fa)
		{
			ll tmp=f[v]+abs(a[u]-a[v]);
			if(tmp>mx1) swap(tmp,mx1);
			if(tmp>mx2) swap(tmp,mx2);
		}
	for(auto v:G[u])
		if(v!=fa)
		{
			g[v]=max(abs(a[v]),mx1+mx2-max(mx2,f[v]+abs(a[u]-a[v]))+abs(a[u]-a[v]));
			dfs2(v,u);
		}
}
void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].pb(v);
		G[v].pb(u);
	}
	dfs1(1,0);
	g[1]=abs(a[1]);
	dfs2(1,0);
	ll ans=0;
	for(int i=1;i<=n;i++)
		ans=max(ans,abs(a[i])+max(f[i],g[i]));
	cout<<ans/2<<'\n';
}
int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--)
		solve();
	return 0;
}