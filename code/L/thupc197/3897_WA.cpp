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
const ll mod=1e9+7;
ll ans;
ll pw2[2020];
int n,k;
vector<int> G[2020];
int a[2020];
bitset<2002> bs[2002];
void dfs(int u,int fa,int rt,int d,int c)
{
	if(fa) if(d+k==abs(a[u]-a[rt])) if(u<rt)
	{
		ans++;
		bs[u][rt]=bs[rt][u]=1;
	}
	if(fa) if(a[u]==a[rt]+d) if(!k) ans=(ans+pw2[c]-1)%mod;
	if(fa) if(a[u]==a[rt]+d) c++;
	for(auto v:G[u])
		if(v!=fa)
			dfs(v,u,rt,d+1,c);
}
void solve()
{
	cin>>n>>k;
	for(int i=1;i<=n;i++) bs[i]=0;
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].pb(v);
		G[v].pb(u);
	}
	for(int i=1;i<=n;i++)
		cin>>a[i];
	ans=n;
	pw2[0]=1;
	for(int i=1;i<=n;i++) pw2[i]=pw2[i-1]*2%mod;
	for(int i=1;i<=n;i++)
		dfs(i,0,i,0,0);
	ll cc=0;
	if(k)
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				cc+=(bs[i]&bs[j]).count();
	ans+=cc/3;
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