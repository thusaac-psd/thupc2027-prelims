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
int fa[N];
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
int du1(int u){
	int cnt=0;
	for(int v:g1[u])if(vis2[v])++cnt;
	for(int v:g2[u])if(vis1[v])++cnt;
	return cnt;
}
int to1(int u){
	int cnt=0;
	for(int v:g1[u])if(vis2[v])return v;
	return 0;
}
int du2(int u){
	int cnt=0;
	for(int v:g1[u])if(vis2[v])++cnt;
	for(int v:g2[u])if(vis1[v])++cnt;
	return cnt;
}
int to2(int u){
	int cnt=0;
	for(int v:g2[u])if(vis1[v])return v;
	return 0;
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
	vector<int> ed;
	for(int x;k--;){
		scanf("%d",&x);
		dfs2(x);
		ed.push_back(x);
		col[x]=1;
	}
//	while(du1(s)==1){
//		vis1[s]=vis2[s]=0;
//		s=to1(s);
//	}
//	int t=0;
//	for(int x:ed)if(vis1[x]){
//		if(t==0)t=x;
//		else t=-1;
//	}
//	while(t!=0&&t!=-1&&du2(t)==1){
//		vis1[t]=vis2[t]=0,col[t]=0;
//		t=to2(t);
//	}
//	col[t]=1;
	sort(e+1,e+m+1);
//	for(int i=1;i<=n;i++){
//		if(col[e[i].u])e[i].u=s;
//		if(col[e[i].v])e[i].v=s;
//	}
	for(int i=1;i<=n;i++)fa[i]=i;
	ll ans=0;
//	for(int i=1;i<=n;i++)printf("%d %d %d\n",vis1[i],vis2[i],col[i]); 
	for(int i=1;i<=m;i++){
		int u=e[i].u,v=e[i].v;
		if(!vis1[u]||!vis2[v])continue;
		ans+=e[i].w;
		u=find(u),v=find(v);
		if(u!=v&&(!col[u]||!col[v])){
			fa[u]=v,col[v]|=col[u];
			ans-=e[i].w;
		}
//		printf("%d %d %d\n",e[i].u,e[i].v,e[i].w); 
//		if(u==v&&!col[u]){
//			col[u]=1;
//			ans-=e[i].w;
////			puts("del1"); 
//		}else if(u!=v){
//			if(!col[u]&&!col[v]){
//				fa[u]=v;
//				ans-=e[i].w;
////				puts("del2");
//			}else if(!col[u]||!col[v]){
//				fa[u]=v;
//				col[v]=1;
//				ans-=e[i].w;
////				puts("del3");
//			}
//		}
	}
	printf("%lld\n",ans);
}
/*
5 5
1 2 2
2 3 1
2 4 2
4 5 2
5 2 2
1 1
3
*/