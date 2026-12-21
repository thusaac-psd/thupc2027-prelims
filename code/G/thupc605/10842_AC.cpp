#include<bits/stdc++.h>
using namespace std;
struct edge{
	int x,y,w;
}d[300005];
int n,m,s,l,cnt;
long long ans;
bool vis[300005],vis2[300005];
vector<int> g[300005];
void dfs(int v){
	vis[v]=1;
	for(int i:g[v]) if(!vis[i]) dfs(i);
}
void dfs2(int v){
	vis2[v]=1;
	for(int i:g[v]) if(!vis2[i]) dfs2(i);
}
namespace dsu{
	int fa[300005];
	bool vis[300005];
	inline void init(){
		iota(fa+1,fa+1+n,1);
	}
	inline int findfather(int v){
		return fa[v]==v?v:fa[v]=findfather(fa[v]);
	}
	inline bool merge(int x,int y){
		x=findfather(x),y=findfather(y);
		return x==y||(vis[x]&&vis[y])?0:(fa[x]=y,vis[y]|=vis[x],1);
	}
}
int main(){
	cin>>n>>m;
	for(int i=1;i<=m;i++) scanf("%d%d%d",&d[i].x,&d[i].y,&d[i].w),g[d[i].x].emplace_back(d[i].y);
	cin>>s>>l;
	dfs(s),dsu::init();
	for(int i=1;i<=n;i++) g[i].clear();
	for(int i=1;i<=m;i++) g[d[i].y].emplace_back(d[i].x);
	for(int i=1,x;i<=l;i++) scanf("%d",&x),dfs2(x),dsu::vis[x]=1;
	for(int i=1;i<=m;i++) if(vis[d[i].x]&&vis[d[i].y]&&vis2[d[i].x]&&vis2[d[i].y]) d[++cnt]=d[i],ans+=d[i].w;
	sort(d+1,d+1+cnt,[](edge x,edge y)->bool{return x.w>y.w;});
	for(int i=1;i<=cnt;i++) if(dsu::merge(d[i].x,d[i].y)) ans-=d[i].w;
	cout<<ans;
	return 0;
}