#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define mkp make_pair
#define pb emplace_back
#define popcnt __builtin_popcountll
const int mod = 998244353;
inline ll read(){
	ll x=0, f=1; int ch=getchar();
	while(ch<'0' || ch>'9') { if(ch=='-') f=-1; ch=getchar(); }
	while(ch>='0' && ch<='9') x=x*10+ch-'0', ch=getchar();
	return x*f;
}
inline int lg2(int x){ return 31^__builtin_clz(x); }
inline ll lg2(ll x){ return 63^__builtin_clzll(x); }
template<typename T>inline void addmod(T &x){ if(x >= mod) x -= mod; }
template<typename T>inline void chkmax(T &a,T b){ a=max(a,b); }
template<typename T>inline void chkmin(T &a,T b){ a=min(a,b); }
inline ll qpow(ll a,ll b){
	ll ans=1, base=a;
	while(b){
		if(b&1) ans=ans*base%mod;
		base=base*base%mod; b>>=1;
	}
	return ans;
}
inline ll INV(ll x){ return qpow(x, mod-2); }

int n,m,fa[300005],u[300005],v[300005],w[300005];
vector<int> E[300005],G[300005];

int find(int x){ if(x!=fa[x])fa[x]=find(fa[x]); return fa[x]; }

bool vis[300005],vis2[300005];

void dfs(int x){
	vis[x]=1;
	for(int y:E[x])if(!vis[y]){
		dfs(y);
	}
}
void dfs2(int x){
	vis2[x]=1;
	for(int y:G[x])if(!vis2[y]){
		dfs2(y);
	}
}
void procedure(){
	n=read(),m=read();
	ll all=0;
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=1;i<=m;i++){
		u[i]=read(),v[i]=read(),w[i]=read();
		E[u[i]].pb(v[i]);
		G[v[i]].pb(u[i]);
	}
	int s=read(),l=read(),lst=0;
	dfs(s);
	while(l--){
		int x=read();		
		dfs2(x);
		if(lst) fa[find(x)]=find(lst);
		lst=x;
	}


	vector<tuple<int,int,int>>edge;
	for(int i=1;i<=m;i++){
		if(vis[u[i]]&&vis2[v[i]]){
			all+=w[i];
			edge.pb(w[i],u[i],v[i]);
		}
	}
	sort(edge.begin(),edge.end(),greater<>());

	for(auto [w,u,v]:edge){
		u=find(u),v=find(v);
		if(u!=v){
			all-=w;
			fa[u]=v;
		}
	}
	printf("%lld\n",all);
}
int main(){
	#ifdef LOCAL
		assert(freopen("test.in","r",stdin));
		assert(freopen("test.out","w",stdout));
	#endif
	ll T=1;
	// math_init();
	while(T--) procedure();
	return 0;
}