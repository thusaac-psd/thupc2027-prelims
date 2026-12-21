#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define int long long
#define cmax(a,b) a=max(a,b)
#define cmin(a,b) a=min(a,b)
#define rst(a,x) memset(a,x,sizeof(a))
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&-(x))
#define FAST ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
#define file(filename) FAST;freopen(filename ".in","r",stdin);freopen(filename ".out","w",stdout);
#define Test(filename,number) FAST;freopen(filename number ".in","r",stdin);freopen(filename ".out","w",stdout);
#define btp __builtin_popcount
#define pb push_back

using namespace std;

const int N(3e5+5);

int n,m,st,deg[N];
bool v1[N],v2[N];
struct edge{
	int u,v,w;
}E[N];
vector <int> G[N];
multiset <int> g[N];

void dfs1(int u){
	v1[u]=1;
	for(int v:G[u]){
		if(!v1[v]) dfs1(v);
	}
}

void dfs2(int u){
	v2[u]=1;
	for(int v:G[u]){
		if(!v2[v]) dfs2(v);
	}
}

void dfs3(int u){
	if(g[u].size()>1) return ;
	for(int v:g[u]){
		g[v].erase(u);
		dfs3(v);
	}
	g[u].clear();
}

signed main(){
	FAST
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v,w;cin>>u>>v>>w;
		E[i]={u,v,w};
	}
	for(int i=1;i<=m;i++){
		auto [u,v,w]=E[i];
		G[u].pb(v);
	}
	int s;cin>>s;
	dfs1(s);
	for(int i=1;i<=n;i++){
		G[i].clear();
	}
	for(int i=1;i<=m;i++){
		auto [u,v,w]=E[i];
		G[v].pb(u);
	}
	int K;cin>>K;
	while(K--){
		int u;cin>>u;
		g[u].insert(n+2);
		dfs2(u);
	}
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1;i<=m;i++){
		auto [u,v,w]=E[i];
		if(v1[u]&&v2[v]) g[u].insert(v),g[v].insert(u);
	}
	sort(E+1,E+m+1,[&](edge x,edge y){
		return x.w<y.w;
	});
	int ans=0;
	dfs3(s);
	for(int i=1;i<=m;i++){
		auto [u,v,w]=E[i];
		if(!v1[u]||!v2[v]) continue;
		if(g[u].count(v)||g[v].count(u)) ans+=w;
		if(g[u].count(v)) g[u].erase(g[u].find(v));
		if(g[v].count(u)) g[v].erase(g[v].find(u));
		dfs3(u);dfs3(v);
	}
	cout<<ans;
	return 0;
}

/*
things to check:
* Will it MLE?
* Is array big enough?
* Do you need long long?
* Is inf big enough?
* max or min?
* Yes,No or YES,NO?
* Is there anything extra to output?
* Did you Countershoot?
* Have you measured the limit data?
* More measurements should be cleared!!!
*/