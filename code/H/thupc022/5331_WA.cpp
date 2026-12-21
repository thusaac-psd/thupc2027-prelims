#include<bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef vector<int> vi;
constexpr int N=2000200;
int n,a[N]; vi v[N]; lr f[N][2],mx[2],mx2[2],ans;
void dfs(int u,int fa)
{
	for(int to:v[u]) if(to!=fa) dfs(to,u);
	rep(i,0,1) mx[i]=mx2[i]=0;
	for(int to:v[u]) if(to!=fa) rep(i,0,1)
	{
		if(f[to][i]>mx2[i]) mx2[i]=f[to][i];
		if(mx2[i]>mx[i]) swap(mx[i],mx2[i]);
	}
	rep(i,0,1)
	{
		f[u][i]=mx2[i],ans+=f[u][i];
		for(int to:v[u]) if(to!=fa) ans-=min(f[to][i],f[u][i]);
	}
	lr s=f[u][0]-f[u][1]+a[u];
	if(s<0)
	{
		lr mn=min(-s,mx[0]-mx2[0]);
		ans+=-(s+mn),f[u][0]+=-s;
	}
	else
	{
		lr mn=min(s,mx[1]-mx2[1]);
		ans+=(s-mn),f[u][1]+=s;
	}
}
void Solve()
{
	cin>>n;
	rep(i,1,n) cin>>a[i];
	rep(i,1,n) v[i].clear();
	rep(i,1,n-1)
	{
		int x,y; cin>>x>>y;
		v[x].eb(y),v[y].eb(x);
	}
	ans=0,dfs(1,0),cout<<ans<<'\n';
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