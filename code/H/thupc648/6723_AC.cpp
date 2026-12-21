#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
typedef long long LL;
vector<int> e[N];
int n;
LL a[N],F[N],G[N];
LL pos(LL x) {return max(0ll,x);}
LL neg(LL x) {return max(0ll,-x);}
void dfs(int u,int fa) {
	LL X=0,Y=0;
	auto upd=[&](LL tmp) {
		if(tmp>X) {Y=X,X=tmp;}
		else if(tmp>Y) {Y=tmp;}
	};
	for(int v:e[u]) if(v!=fa) {
		dfs(v,u);
		LL xx=F[v],yy=G[v];
		LL p=max(pos(a[v])-pos(a[u]),neg(a[v])-neg(a[u]));
		LL q=max(pos(a[u])-pos(a[v]),neg(a[u])-neg(a[v]));
		upd(xx+p);
		upd(max(0ll,yy-q));
	}
	F[u]=X; G[u]=Y;
}
void solve() {
	scanf("%d",&n);
	for(int i=1; i<=n; i++) e[i].clear();
	for(int i=1; i<=n; i++) scanf("%lld",&a[i]);
	for(int i=1; i<n; i++) {
		int u,v; scanf("%d%d",&u,&v);
		e[u].push_back(v); e[v].push_back(u);
	}
	dfs(1,0);
	printf("%lld\n",abs(a[1])+F[1]+G[1]);
}
int main() {
	int t; scanf("%d",&t);
	for(; t; t--) solve();
	return 0;
}