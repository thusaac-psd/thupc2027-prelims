#include<bits/stdc++.h>
# define Maxn 2000005
# define ll long long
using namespace std;
int T,n,a[Maxn],u,v;

int head[Maxn],tot=1;
struct Node {int to,next;ll w;}e[Maxn<<1];
void add(int u,int v,ll w) {
	e[tot]={v,head[u],w};
	head[u]=tot++;
}

ll f[Maxn],g[Maxn];
void dfs(int rt,int fa) {
	g[rt]=abs(a[rt]);
	for(int i=head[rt];i;i=e[i].next) {
		int to=e[i].to;
		if(to==fa) continue ;
		dfs(to,rt);
		
		f[rt]=max(f[rt],g[rt]+g[to]-abs(a[to])+e[i].w);
		f[rt]=max(f[rt],f[to]);
		g[rt]=max(g[rt],g[to]-abs(a[rt])+e[i].w);
	}
	g[rt]+=abs(a[rt]);
}

ll ans;

int main() {
//	freopen("test.in","r",stdin);
	
	scanf("%d",&T);
	while(T--) {
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<n;i++) {
			scanf("%d%d",&u,&v);
			add(u,v,abs(a[u]-a[v]));
			add(v,u,abs(a[u]-a[v]));
			
		}
		dfs(1,0);
		printf("%lld\n",max(f[1],g[1])/2);
		
		for(int i=1;i<=n;i++) head[i]=f[i]=g[i]=0;
		tot=1;
	}
	
	return 0;
}