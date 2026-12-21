#include<bits/stdc++.h>
#include<cassert>
#define maxn 550100
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define int long long
inline ll sqr(ll x){return x*x;}
inline ll min(ll x,ll y){return x+=(y<x)*(y-x);}
inline ll max(ll x,ll y){return x+=(x<y)*(y-x);}
inline ll min(ll x,ll y,ll z){return min(min(x,y),z);}
inline ll max(ll x,ll y,ll z){return max(max(x,y),z);}
using namespace std;
mt19937_64 yrand((std::chrono::high_resolution_clock::now()).time_since_epoch().count());
const int Mod=998244353,N=2e5,inf=(int)1e18+7,Inv=(Mod+1)/2,Blen=1000,V=1e9;
inline int reduce(int x){return x-(x>=Mod)*Mod;}
inline int reduce(int x,int Mod){return x-(x>=Mod)*Mod;}

int n,m,S,l,tg[maxn],ans,fa[maxn],vis[2][maxn];
vector<pair<int,int> >e[2][maxn];
vector<tuple<int,int,int> >E;
inline int find(int x){
	return fa[x]==x?x:fa[x]=find(fa[x]);
}
void dfs(int x,int op){
	if(vis[op][x]) return;
	vis[op][x]=1;
	for(auto i:e[op][x]){
		int v=get<0>(i);
		dfs(v,op);
	}
}
inline void solve(int){
	E.clear();
	for(int i=1;i<=n;i++) e[0][i].clear(),e[1][i].clear(),vis[0][i]=vis[1][i]=0;
	cin>>n>>m;
	for(int i=1,u,v,w;i<=m;i++) cin>>u>>v>>w,e[0][u].emplace_back(v,w),e[1][v].emplace_back(u,w);
	cin>>S>>l;
	dfs(S,0);
	for(int i=1,x;i<=l;i++) cin>>x,tg[x]=1,dfs(x,1);
	int ans=0;
	for(int i=1;i<=n;i++) if(vis[0][i]){
		for(auto j:e[0][i]) if(vis[1][j.fi]){
			E.emplace_back(j.se,i,j.fi);
			ans+=j.se;
		}
	}
	sort(E.begin(),E.end(),greater<tuple<int,int,int> >());
	for(int i=1;i<=n;i++) fa[i]=i;
	for(auto i:E){
		int x=get<0>(i),u=get<1>(i),v=get<2>(i);
		if((u=find(u))==(v=find(v))) continue;
		if(tg[u]&&tg[v]) continue;
		ans-=x;
		tg[u]|=tg[v],fa[v]=u;
	}
	cout<<ans<<'\n';
}
signed main(){
	// #define FILE "test"
	#ifdef LOCAL
	assert(freopen("test.in","r",stdin));
	assert(freopen("test.out","w",stdout));
	#elif !defined(ONLINE_JUDGE)&&defined(FILE)
	assert(freopen(FILE".in","r",stdin));
	assert(freopen(FILE".out","w",stdout));
	#endif
	ios::sync_with_stdio(0),cin.tie(0);
	// init();
	signed T=1;
	// cin>>T;
	for(int Tid=0;Tid<T;Tid++) solve(Tid);
	cerr<<"Time: "<<clock()*1000/CLOCKS_PER_SEC<<" ms\n";
	return 0;
}