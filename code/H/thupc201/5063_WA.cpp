#include<bits/stdc++.h>
#include<cassert>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf
#define mod
#define maxn 2000006
#define int long long
#define pb push_back
#define popc __builtin_popcountll
#define pii std::pair<int,int>
#define arr(x) std::array<int,x>
#define fi first
#define se second
bool Mst;
int T,n,val[maxn];
std::vector<int> to[maxn];
int a[maxn],b[maxn],ans;
std::vector<int> vec[maxn];
void dfs(int x,int fa){
	int _a=0,_b=0;
	if(val[x]>0) _a=val[x];
	else _b=-val[x];
	for(int v:to[x]) if(v!=fa){
		dfs(v,x);
		vec[x].pb(std::max(0ll,a[v]-_a));
		vec[x].pb(std::max(0ll,b[v]-_b));
	}
	std::sort(vec[x].begin(),vec[x].end());
	int sz=vec[x].size();
	if(!sz) a[x]=_a,b[x]=_b;
	else{
		int dlt=vec[x][sz-2];
		a[x]=_a+dlt,b[x]=_b+dlt;
	}
	ans+=a[x]+b[x];
	for(int v:to[x]) if(v!=fa){
		ans-=std::min(a[x],a[v])+std::min(b[x],b[v]);
	}
}
void prts(){
	scanf("%lld",&n);
	for(int i=1;i<=n;i++){
		scanf("%lld",&val[i]);
	}
	for(int i=1,u,v;i<n;i++){
		scanf("%lld%lld",&u,&v);
		to[u].pb(v),to[v].pb(u);
	}
	ans=0,dfs(1,0);
	printf("%lld\n",ans);
}
void clr(){
	for(int i=1;i<=n;i++){
		to[i].clear(),vec[i].clear();
	}
}
bool Med;
signed main(){
	fprintf(stderr,"used: %lld MB\n" ,(&Med-&Mst)/1024/1024);
	scanf("%lld",&T);
	while(T--) prts(),clr();
	return 0;
}
