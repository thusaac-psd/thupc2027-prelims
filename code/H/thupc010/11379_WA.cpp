#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l+r)>>1)
#define lowbit(x) ((x)&(-x))
#define all(x) (x).begin(),(x).end()
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define add(x,y) (x=((x+y>=mod)?(x+y-mod):(x+y)))
int const N=2e6+10;
int n,a[N],del[N];
vector<int>e[N];
inline void dfs(int x,int fa){
	for (auto v:e[x]){
		if (v==fa) continue;
		dfs(v,x),del[x]=max(del[x],del[v]);
	}
}
inline void solve(){
	cin>>n;
	rep(i,1,n) cin>>a[i],e[i].clear();
	rep(i,1,n-1){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int mi=1;
	rep(i,2,n) if (a[i]<a[mi]) mi=i;
	int ans=0;
	if (a[mi]<0){
		ans=-a[mi];
		rep(i,1,n) del[i]=max(-a[i],0ll);
		dfs(mi,0);
		rep(i,1,n) a[i]+=del[i];
	}
	rep(i,1,n) a[i]=-a[i];
	mi=1;
	rep(i,2,n) if (a[i]<a[mi]) mi=i;
	if (a[mi]<0){
		ans+=-a[mi];
		rep(i,1,n) del[i]=max(-a[i],0ll);
		dfs(mi,0);
		rep(i,1,n) a[i]+=del[i];
	}
	rep(i,1,n) ans+=a[i];
	cout<<ans<<'\n';
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int t=1;
	cin>>t;
	while (t--) solve();
//	cerr<<"Time:"<<(double)clock()/CLOCKS_PER_SEC<<"s\n";
	return 0;
}