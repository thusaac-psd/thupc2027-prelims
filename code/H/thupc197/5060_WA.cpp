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
ll f1[2002000],f2[2002000],g1[2002000],g2[2002000];
ll diff1[2002000],diff2[2002000];
void dfs1(int u,int fa)
{
	f1[u]=f2[u]=0;
	for(auto v:G[u])
		if(v!=fa)
		{
			dfs1(v,u);
			f1[u]=max(f1[u],f1[v]+max(0ll,a[u]-a[v]));
			f2[u]=max(f2[u],f2[v]+max(0ll,a[v]-a[u]));
		}
}
void dfs2(int u,int fa)
{
	ll mx11=g1[u],mx12=0;
	ll mx21=g2[u],mx22=0;
	for(auto v:G[u])
		if(v!=fa)
		{
			ll tmp=f1[v]+max(0ll,a[u]-a[v]);
			if(tmp>mx11) swap(tmp,mx11);
			if(tmp>mx12) swap(tmp,mx12);
			tmp=f2[v]+max(0ll,a[v]-a[u]);
			if(tmp>mx21) swap(tmp,mx21);
			if(tmp>mx22) swap(tmp,mx22);
		}
	diff1[u]=mx11-mx12;
	diff2[u]=mx21-mx22;
	for(auto v:G[u])
		if(v!=fa)
		{
			g1[v]=(mx11+mx12-max(mx12,f1[v]+max(0ll,a[u]-a[v])))+max(0ll,a[v]-a[u]);
			g2[v]=(mx21+mx22-max(mx22,f2[v]+max(0ll,a[v]-a[u])))+max(0ll,a[u]-a[v]);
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
	dfs2(1,0);
	ll ans=1ll*inf*inf;
	for(int i=1;i<=n;i++)
	{
		ll c1=max(f1[i],g1[i]);
		ll c2=max(f2[i],g2[i]);
		ll rem=a[i]-c1+c2;
		ll save=0;
		if(rem<0) save+=min(-rem,diff1[i]);
		if(rem>0) save+=min(rem,diff2[i]);
		ans=min(ans,c1+c2+abs(rem)-save);
	}
	cout<<ans<<'\n';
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