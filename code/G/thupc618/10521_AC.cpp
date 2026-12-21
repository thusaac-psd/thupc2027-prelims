#include<bits/stdc++.h>
#define LL long long 
#define pb push_back
#define ci const int 
using namespace std;
const int N=3e5+15;
int f[N],from[N],to[N],su[N],vis1[N],vis2[N],K,id[N],n,m,S,W;
vector<int>V1[N],V2[N];
LL ans;
int find(int x){
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
void dfs1(ci s){
	if(vis1[s]==1) return ;
	vis1[s]=1;
	for(int v:V1[s]) dfs1(v);
}
void dfs2(ci s){
	if(vis2[s]==1) return ;
	vis2[s]=1;
	for(int v:V2[s]) dfs2(v);
}
int cmp(int x,int y){
	return su[x]>su[y];
}
int main(){
	scanf("%d %d",&n,&m);
	for(int i=1; i<=m; ++i){
		scanf("%d %d %d",&from[i],&to[i],&su[i]);
		V1[from[i]].pb(to[i]);
		V2[to[i]].pb(from[i]);
	}
	scanf("%d %d",&S,&K);
	dfs1(S);
	for(int i=1; i<=n; ++i) f[i]=i;
	for(int i=1; i<=K; ++i){
		int x;
		scanf("%d",&x);
		dfs2(x);
		if(W==0) W=x;
		else f[x]=W;
	}
	for(int i=1; i<=n; ++i) vis1[i]&=vis2[i];
	int len=0;
	for(int i=1; i<=m; ++i){
		if(vis1[from[i]]==1 && vis1[to[i]]==1) id[++len]=i,ans+=su[i];
	}
	sort(id+1,id+1+len,cmp);
	for(int p=1; p<=len; ++p){
		int i=id[p];
		int x=from[i],y=to[i];
		x=find(x),y=find(y);
		if(x!=y){
			ans-=su[i];
			f[x]=y; 
		}
	}
	printf("%lld\n",ans);
}