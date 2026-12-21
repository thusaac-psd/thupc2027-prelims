#include<bits/stdc++.h>
using namespace std;
#define se second
#define fi first
#define eb emplace_back
#define pb push_back
#define lowbit(x) (x&(-x))
#define popcount(x) __builtin_popcount(x)
#define cpy(a,b,n) memcpy(a,b,(n)<<2)
#define clr(a,n) memset(a,0,(n)<<2)
typedef long long ll;
constexpr int N=2000005;
vector<int>e[N];
struct node{
	ll l,r;
}f[N];
ll a[N];
int n;
void dfs(const int k,const int fa=0)
{
	ll mx=0,mx2=0,d=0;
	int mxi=0;
	for(int i:e[k])
		if(i!=fa)
		{
			dfs(i,k);
			if(a[i]*a[k]>=0)
				d=f[i].r+(abs(a[k])>abs(a[i])?0:abs(a[i]-a[k]));
			else
				d=f[i].r+abs(a[i]);
			//cerr<<k<<':'<<d<<endl;
			if(d>=mx)
				mx2=mx,mx=d,mxi=i;
			else if(d>=mx2)
				mx2=d;
		}
	if(!mxi)
	{
		f[k]={0,0};
		return;
	}
	ll l=(a[mxi]<0?a[mxi]:0)-f[mxi].l,r=(a[mxi]>0?a[mxi]:0)+f[mxi].l;
	mx2=max(mx2,min(r-(a[k]>0?a[k]:0),(a[k]<0?a[k]:0)-l));
	//cerr<<k<<':'<<mx<<' '<<mx2<<' '<<mxi<<endl;
	f[k]={max(0LL,mx2),mx};
}
void solve()
{
	int u,v;
	cin>>n;
	for(int i=1;i<=n;++i)
		cin>>a[i],e[i].clear();
	for(int i=1;i<n;++i)
		cin>>u>>v,e[u].pb(v),e[v].pb(u);
	dfs(1);
	//cerr<<f[1].r<<endl;
	cout<<f[1].r+f[1].l+abs(a[1])<<'\n';
}
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T;
	cin>>T;
	while(T--)
		solve();
	return 0;
}