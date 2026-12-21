#include<bits/stdc++.h>
using namespace std;

#define X first
#define Y second
#define int long long
#define pb emplace_back
const int M=2e6+5,inf=1e18;
using pii=pair<int,int>;
int n,a[M],f[M],col[M];
vector<int>g[M],E[M]; pii ran[M];
inline void dfs1(int x,int fa){
	for(int y:g[x]) if(y!=fa){
		if(a[y]!=a[x]) E[col[x]].pb(col[y]);
		else col[y]=col[x];
		dfs1(y,x);
	}
}
inline void dfs2(int x,int fa){
	auto &[L,R]=ran[x];
	L=R=max(0ll,-a[x]);
	auto upd=[&](int x){
		if(x>=R) L=R,R=x;
		else if(x>=L) L=x;
	};
	for(int y:E[x]) if(y!=fa){
		dfs2(y,x);
		int dep=a[y]-a[x];
		upd(ran[y].Y+max(0ll,dep));
		upd(ran[y].X+min(0ll,dep));
	}
	f[x]=L+R+a[x];
}
inline void OIer_WiFi(){
	scanf("%lld",&n);
	for(int i=1;i<=n;++i) scanf("%lld",a+i);
	for(int i=1,u,v;i<n;++i){
		scanf("%lld%lld",&u,&v);
		g[u].pb(v),g[v].pb(u);
	}
	iota(col+1,col+1+n,1);
	dfs1(1,0),dfs2(1,0);
	printf("%lld\n",f[1]);
	for(int i=1;i<=n;++i) E[i].clear(),g[i].clear();
}
signed main(){
	int T; scanf("%lld",&T);
	while(T--) OIer_WiFi();
	return 0;
}