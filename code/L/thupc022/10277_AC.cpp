#include<bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef vector<int> vi;
constexpr int N=2020,mod=1e9+7;
void Reduce(int &_) { _>=mod&&(_-=mod); }
int Abs(int x) { return x<0? -x:x; }
int n,k,a[N],id[N],fa[N],fa2[N],tp,stk[N],g[N],sum[N][N],f[N],iv[N],z[N],w[N],ans; vi v[N];
void dfs(int u)
{
	stk[++tp]=u;
	if(tp<=(-k>>1)) fa2[u]=0;
	else fa2[u]=stk[tp-(-k>>1)+1];
	for(int to:v[u]) if(to!=fa[u]) fa[to]=u,g[to]=g[u]+1,dfs(to);
	--tp;
}
void calc(int u)
{
	if(k)
	{
		int s=1; for(int to:v[u]) if(to!=fa[u]) s=(ull)s*(sum[u][to]+1)%mod;
		for(int to:v[u]) if(to!=fa[u]) z[to]=(ull)s*iv[sum[u][to]+1]%mod;
		ans=(ans+(ull)w[u]*(s+mod-1))%mod;
	}
	else
	{
		for(int to:v[u]) if(to!=fa[u])
		{
			z[to]=f[to]? 2:1;
			if(f[to]) Reduce(ans+=w[u]);
		}
	}
	for(int to:v[u]) if(to!=fa[u]) w[to]=(ull)w[u]*z[to]%mod,calc(to);
}
void dfs0(int u,int fa)
	{ for(int to:v[u]) if(to!=fa) g[to]=g[u]+1,dfs0(to,u); }
void Solve()
{
	cin>>n>>k;
	rep(i,1,n) v[i].clear();
	rep(i,1,n-1)
	{
		int x,y; cin>>x>>y;
		v[x].eb(y),v[y].eb(x);
	}
	rep(i,1,n) cin>>a[i];
	if(k&1||k>0)
	{
		int s=n; rep(i,1,n)
		{
			g[i]=0,dfs0(i,0);
			rep(j,i+1,n) if(Abs(a[i]-a[j])==g[j]+k) ++s;
		}
		cout<<s<<'\n'; return;
	}
	rep(i,1,n) id[i]=i;
	sort(id+1,id+1+n,[](int x,int y) { return a[x]>a[y]; } );
	iv[1]=1; rep(i,2,n+1) iv[i]=(ull)(mod-mod/i)*iv[mod%i]%mod;
	ans=n; rep(i,1,n)
	{
		fa[id[i]]=g[id[i]]=0,dfs(id[i]);
		if(k)
		{
			rep(j,1,n) for(int k:v[j]) sum[j][k]=0;
			rep(j,i+1,n) if(a[id[i]]-a[id[j]]==g[id[j]]+k)
				++sum[fa[fa2[id[j]]]][fa2[id[j]]];
		}
		else
		{
			rep(j,1,n) f[j]=0;
			rep(j,i+1,n) if(a[id[i]]-a[id[j]]==g[id[j]]+k) f[id[j]]=1;
		}
		w[id[i]]=1,calc(id[i]);
	}
	cout<<ans<<'\n';
}
int main()
{
#ifdef LOCAL
	string fpre="test",isuf="in",osuf="out";
	assert(freopen((fpre+"."+isuf).c_str(),"r",stdin));
	assert(freopen((fpre+"."+osuf).c_str(),"w",stdout));
#endif
	ios::sync_with_stdio(0),cin.tie(0);
	int T; cin>>T;
	while(T--) Solve();
	return 0;
}