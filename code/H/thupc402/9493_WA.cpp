#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
const int N=2e6+5;
int n,_;
ll a[N],ans,f[N],g[N];
vector<int>e[N];
struct node{ll d,v;};
bool cmp(int x,int y){return a[x]<a[y];}
void dfs(int u,int fa){
	if(a[u]>=0)f[u]=a[u],g[u]=0;
	else f[u]=0,g[u]=-a[u];
	for(auto v : e[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
	vector<ll>D;
	for(auto v : e[u]){
		if(v==fa)continue;
		D.push_back(max(0ll,f[v]-f[u]));
		D.push_back(max(0ll,g[v]-g[u]));
	}
	sort(D.begin(),D.end(),greater<ll>());
	if((int)D.size()>1)f[u]+=D[1],g[u]+=D[1];
	ans+=f[u]+g[u];
	for(auto v : e[u])
		if(v!=fa)ans-=min(f[v],f[u])+min(g[v],g[u]);
}
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i)e[i].clear();
	for(int i=1;i<=n;++i)
		scanf("%lld",&a[i]);
	for(int i=1,u,v;i<n;++i){
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans=0;
	dfs(1,0);
	printf("%lld\n",ans);
}
int main(){
	scanf("%d",&_);
	while(_--)solve();
	return 0;
}