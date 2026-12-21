#include<bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef vector<int> vi;
constexpr int N=2000200;
int Abs(int x) { return x<0? -x:x; }
int n,a[N]; lr mx[N],ans; vi v[N];
void dfs(int u,int fa)
{
	for(int to:v[u]) if(to!=fa) dfs(to,u);
	lr mx1=Abs(a[u]),mx2=Abs(a[u]);
	for(int to:v[u]) if(to!=fa)
	{
		lr tmp=mx[to]+Abs(a[u]-a[to]);
		if(tmp>mx2) { mx2=tmp; if(mx2>mx1) swap(mx1,mx2); }
	}
	ans=max(ans,mx1+mx2),mx[u]=mx1;
}
void Solve()
{
	cin>>n;
	rep(i,1,n) v[i].clear();
	rep(i,1,n) cin>>a[i];
	rep(i,1,n-1)
	{
		int x,y; cin>>x>>y;
		v[x].eb(y),v[y].eb(x);
	}
	ans=0,dfs(1,0),cout<<(ans>>1)<<'\n';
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