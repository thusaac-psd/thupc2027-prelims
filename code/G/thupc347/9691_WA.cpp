#include<bits/stdc++.h>
#define maxn 300005
#define int long long
#define pb push_back
using namespace std;
int dfn[maxn],ins[maxn],low[maxn],dfncnt,ok;
int st[maxn],top,q[maxn],head,tail,tot,ans,ecnt;
int SS,Q[maxn],in[maxn],len,dde[maxn],g[maxn],fa[maxn];
int n,m,bel[maxn],s[maxn],f[maxn],a[maxn],de[maxn];
vector<int> GG[maxn],scc[maxn],GGG[maxn];
vector<pair<int,int> > G[maxn];
struct node{int u,v,w;}e[maxn];
bool operator < (node x,node y){return x.w>y.w;}
int find(int x){return (fa[x]==x)?x:(fa[x]=find(fa[x]));}
void tarjan(int x)
{
	low[x]=dfn[x]=++dfncnt;
	ins[x]=1;
	st[++top]=x;
	for(auto [v,w]:G[x])
	{
		if(!dfn[v]) tarjan(v),low[x]=min(low[x],low[v]);
		else if(ins[v]) low[x]=min(low[x],dfn[v]);
	}
	if(dfn[x]==low[x])
	{
		++tot;
		do  scc[tot].pb(st[top]),bel[st[top]]=tot,
			s[tot]+=a[st[top]],ins[st[top--]]=0;
		while(st[top+1]!=x);
	}
}
void build()
{
	for(int i=1;i<=tot;i++) 
		for(auto u:scc[i])
			for(auto [v,w]:G[u]) 
				if(i!=bel[v])
					GG[i].pb(bel[v]),
                    GGG[bel[v]].pb(i),
                    dde[i]++,
					de[bel[v]]++;
}
signed main()
{
	scanf("%lld%lld",&n,&m);
	for(int i=1;i<=n;i++) fa[i]=i;
	for(int i=1;i<=m;i++) 
	{
		int u,v,w;
		scanf("%lld%lld%lld",&u,&v,&w);
		G[u].pb({v,w});
	}
    scanf("%lld%lld",&SS,&len);
    for(int i=1;i<=len;i++) scanf("%lld",&Q[i]),in[Q[i]]=1;
	for(int i=1;i<=n;i++)
		if(!dfn[i]) tarjan(i);
	build();

    head=1;tail=0;
	for(int i=1;i<=tot;i++) if(!de[i]) q[++tail]=i;
    f[bel[SS]]=1;
	while(head<=tail)
	{
		int u=q[head++];
		for(auto v:GG[u])
		{
			f[v]|=f[u];
			de[v]--;
			if(!de[v]) q[++tail]=v;
		}
	}

    head=1;tail=0;
	for(int i=1;i<=tot;i++) if(!dde[i]) q[++tail]=i;
    for(int i=1;i<=len;i++) g[bel[Q[i]]]=1;
	while(head<=tail)
	{
		int u=q[head++];
		for(auto v:GGG[u])
		{
			g[v]|=g[u];
			dde[v]--;
			if(!dde[v]) q[++tail]=v;
		}
	}
    for(int i=1;i<=n;i++){
        for(auto [v,w]:G[i]){
            if(f[bel[i]] && f[bel[v]] && g[bel[i]] && g[bel[v]]){
                e[++ecnt]=(node){i,v,w};
                ans+=w;
            }
        }
    }
    sort(e+1,e+1+ecnt);
    // for(int i=1;i<=n;i++) printf("%lld ",f[i]);puts("");
    // for(int i=1;i<=n;i++) printf("%lld ",g[i]);puts("");
    for(int i=1;i<=ecnt;i++){
        if(in[e[i].u] || in[e[i].v]){
            if(!ok && (in[e[i].u] + in[e[i].v])==1) ans-=e[i].w,ok=1;
            continue;
        }
        int r1=find(e[i].u),r2=find(e[i].v);
        if(r1==r2) continue;
        else fa[r1]=r2,ans-=e[i].w;
    }
    printf("%lld\n",ans);
}