#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=3e5+10;
int n,m;
struct edge{
	int u,v,w;
	bool operator<(const edge h)const{
		return w>h.w;
	}
}e[N];
vector<int> g1[N],g2[N]; 
int vis1[N],vis2[N],col[N];
int fa[N],sz[N];
void dfs1(int u){
	if(vis1[u])return;
	vis1[u]=1;
	for(int v:g1[u])dfs1(v);
}
void dfs2(int u){
	if(vis2[u])return;
	vis2[u]=1;
	for(int v:g2[u])dfs2(v);
}
int find(int x){
	return fa[x]==x?x:fa[x]=find(fa[x]);
}
signed main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++){
		scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
		g1[e[i].u].push_back(e[i].v);
		g2[e[i].v].push_back(e[i].u);
	}
	int s,k;
	scanf("%d%d",&s,&k);
	dfs1(s);
	for(int x;k--;){
		scanf("%d",&x);
		dfs2(x);
		col[x]=1;
	}
	sort(e+1,e+m+1);
	for(int i=1;i<=n;i++)fa[i]=i,sz[i]=col[i];
	ll ans=0;
//	for(int i=1;i<=n;i++)printf("%d %d\n",vis1[i],vis2[i]); 
	for(int i=1;i<=m;i++){
		int u=e[i].u,v=e[i].v;
		if(!vis1[u]||!vis2[v])continue;
		ans+=e[i].w;
		u=find(u),v=find(v);
		if(u==v&&!col[u]){
			col[u]=1;
			ans-=e[i].w;
		}else if(u!=v){
			if(!col[u]&&!col[v]){
				fa[u]=v;
				ans-=e[i].w;
			}else if(!col[u]||!col[v]){
				fa[u]=v;
				col[v]=1;
				ans-=e[i].w;
			}
		}
	}
	printf("%lld\n",ans);
}