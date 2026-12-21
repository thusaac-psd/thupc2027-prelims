#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e6+5;
int n,a[N],head[N<<1],edgenum;
ll dis[N<<1],mx;
struct edge{int v,next,w;}e[N<<2];
void add(int u,int v,int w){
	e[++edgenum]=edge{v,head[u],w};
	head[u]=edgenum;
}
void dfs(int u,int fa){
	for(int i=head[u],v;i;i=e[i].next)
		if((v=e[i].v)^fa)dis[v]=dis[u]+e[i].w,dfs(v,u);
}
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	edgenum=0;
	for(int i=1;i<=2*n;i++)head[i]=0,dis[i]=0;
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		add(u,v,abs(a[u]-a[v]));
		add(v,u,abs(a[u]-a[v]));
	}for(int i=1;i<=n;i++){
		add(i,i+n,abs(a[i]));
		add(i+n,i,abs(a[i]));
	}
	dfs(1,0);ll mx=0;int rt=0;
	for(int i=1;i<=2*n;i++)
		if(dis[i]>mx)mx=dis[i],rt=i;
	// cout<<mx<<"\n";
	dis[rt]=0;dfs(rt,0);mx=0;
	for(int i=1;i<=2*n;i++)mx=max(mx,dis[i]);
	if(n==1)mx=abs(a[1])*2;
	printf("%lld\n",mx/2);
}
int main(){
	int T;scanf("%d",&T);
	while(T--)solve();
}