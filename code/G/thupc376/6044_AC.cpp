#include<bits/stdc++.h>
#define int long long
using namespace std;const int N=3e5+5,inf=1e9;
int n,m;vector<int> v[N],g[N];
struct Edge{
	int x,y,w;
	inline friend bool operator <(const Edge a,const Edge b){return a.w<b.w;}
};vector<Edge> E1,E2;bool S[N],T[N];
inline void dfs(int x,bool *vis,vector<int> *v){
	vis[x]=1;
	for(int t:v[x])if(!vis[t])dfs(t,vis,v);
}
struct DSU{
	int f[N];
	inline void init(int _n){for(int i=1;i<=n;i++)f[i]=i;}
	inline int fnd(int x){return (f[x]==x?x:f[x]=fnd(f[x]));}
	inline bool merge(int x,int y){return (fnd(x)==fnd(y)?0:(f[fnd(x)]=fnd(y),1));}
}dsu;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n>>m;
	while(m--){int x,y,w;cin>>x>>y>>w,v[x].emplace_back(y),g[y].emplace_back(x),E1.emplace_back(Edge{x,y,w});}
	int s,l,e=n+1;cin>>s>>l;int tot=0;
	while(l--){int x;cin>>x,g[e].emplace_back(x),E2.emplace_back(Edge{x,e,inf}),tot+=inf;}
	dfs(s,S,v),dfs(e,T,g);
	for(Edge x:E1)if(S[x.x]&&T[x.y])tot+=x.w,E2.emplace_back(x);
	sort(E2.begin(),E2.end()),reverse(E2.begin(),E2.end()),dsu.init(n+1);
	for(Edge x:E2)tot-=dsu.merge(x.x,x.y)*x.w;
	return cout<<tot<<"\n",0;
}