#include<bits/stdc++.h>
using namespace std;
#define N 300010
#define ll long long
int n,m,s,l;
bool flag[N];
struct EDGE{
	int x,y,w;
}e[N];
int fa[N];
int get(int x){
	return fa[x]==x?x:fa[x]=get(fa[x]);
}
bool cmp(EDGE x,EDGE y){
	return x.w>y.w;
}
ll ans;
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i){
		scanf("%d%d%d",&e[i].x,&e[i].y,&e[i].w);
	}
	for(int i=1;i<=n;++i)fa[i]=i;
	scanf("%d%d",&s,&l);
	for(int i=1;i<=l;i++){
		int x;scanf("%d",&x);flag[x]=1;
	}
	for(int i=1;i<=m;++i){
		ans+=e[i].w;
		if(flag[e[i].x])e[i].x=0;
		if(flag[e[i].y])e[i].y=0;
	}
	sort(e+1,e+m+1,cmp);
	for(int i=1;i<=m;++i){
		int x=e[i].x,y=e[i].y;
		x=get(x);y=get(y);
		if(x==y)continue;ans-=e[i].w;
		fa[x]=y;
	}
	printf("%lld\n",ans);
}