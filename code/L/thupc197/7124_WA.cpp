//Author: Kevin
#include<bits/stdc++.h>
#include<bits/extc++.h>
//#pragma GCC optimize("O2")
using namespace std;
using namespace __gnu_pbds;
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
using ht=gp_hash_table<int,int>;
void die(string S){puts(S.c_str());exit(0);}
const ll mod=1e9+7;
ll ans;
ll pw2[2020];
ll inv[2020];
int n,k;
vector<int> G[2020];
int eid[2020][2020];
int a[2020];
int cnt_2[4040][2020];
void dfs(int u,int fa,int rt,int d,int c)
{
	if(fa) if(d+k==abs(a[u]-a[rt])) if(u<rt) ans++;
	if(fa) if(a[u]==a[rt]+d) if(!k) ans=(ans+pw2[c]-1)%mod;
	if(fa) if(a[u]==a[rt]+d) c++;
	for(auto v:G[u])
		if(v!=fa)
			dfs(v,u,rt,d+1,c);
}
void dfs1(int u,int fa,int d,int val)
{
	if(d*2==-k)
	{
		cnt_2[eid[u][fa]][val]++;
		return ;
	}
	for(auto v:G[u])
		if(v!=fa)
			dfs1(v,u,d+1,val);
}
ll memo[2002];
int go[2002];
void dfs2(int u,int fa,int rt,int d,ll all)
{
	if(d>=-k/2)
		for(auto v:G[u])
			if(v!=fa)
				memo[v]=cnt_2[eid[u][v]][go[d]];
	if(fa&&d>=-k/2)
	{
		ll sm=0;
		ll tot=1;
		for(auto v:G[u])
			if(v!=fa)
			{
				ll wt=memo[v];
				sm=(sm+wt)%mod;
				tot=tot*(wt+1)%mod;
			}
		ans=(ans+all*(tot-1))%mod;
		ans=(ans+mod-sm)%mod;
	}
	if(d<-k/2)
	{
		for(auto v:G[u])
			if(v!=fa)
				dfs2(v,u,rt,d+1,all);
		return ;
	}
	ll prod=all;
	for(auto v:G[u])
		if(v!=fa)
		{
			ll wt=memo[v];
			prod=prod*(wt+1)%mod;
		}
	for(auto v:G[u])
		if(v!=fa)
			dfs2(v,u,rt,d+1,prod*inv[memo[v]+1]%mod);
}
void solve()
{
	cin>>n>>k;
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		eid[u][v]=i;
		eid[v][u]=i+n-1;
		G[u].pb(v);
		G[v].pb(u);
	}
	inv[1]=1;
	for(int i=2;i<=n+1;i++) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	for(int i=1;i<=(n-1)*2;i++) for(int j=1;j<=n+1;j++) cnt_2[i][j]=0;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	vector<int> pl;
	for(int i=1;i<=n;i++) pl.pb(a[i]);
	srt(pl);
	uni(pl);
	ans=n;
	pw2[0]=1;
	for(int i=1;i<=n;i++) pw2[i]=pw2[i-1]*2%mod;
	for(int i=1;i<=n;i++)
		dfs(i,0,i,0,0);
	if(k%2==0&&k<0)
	{
		vector<pii> ord;
		for(int i=1;i<=n;i++) ord.pb(a[i],i);
		rsrt(ord);
		for(auto [val,i]:ord)
		{
			dfs2(i,0,i,0,1);
			int p=0;
			for(int dis=0;dis<=n;dis++)
			{
				while(p<sz(pl)&&pl[p]<a[i]+dis+k/2) p++;
				if(p==sz(pl)||pl[p]!=a[i]+dis+k/2) go[dis]=n+1;
				else go[dis]=p+1;
			}
			dfs1(i,0,0,ub(pl,a[i]));
		}
	}
	ans%=mod;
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