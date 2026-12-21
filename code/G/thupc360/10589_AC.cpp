#include<bits/stdc++.h>
using namespace std;
#define N 300005
vector<int>G[N];
int n,m;
struct Edge{
    int u,v,w;
    bool operator<(const Edge &o)const{
        return w>o.w;
    }
}e[N];
typedef long long ll;
int visa[N],visb[N];
int S,l,T;
int visq[N];
void dfs1(int x){
    visa[x]=1;
    for(int v:G[x])if(!visa[v])dfs1(v);
}
void dfs2(int x){
    visb[x]=1;
    for(int v:G[x])if(!visb[v])dfs2(v);
}
bool check(int x){
    return visa[x] && visb[x];
}
int fa[N];
int find(int x){
    return fa[x]==x?x:fa[x]=find(fa[x]);
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;i++){
        scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
    }
    scanf("%d%d",&S,&l);
    scanf("%d",&T);
    for(int i=1;i<l;i++){
        int x;
        scanf("%d",&x);
        visq[x]=1;
    }
    for(int i=1;i<=m;i++)G[e[i].u].push_back(e[i].v);
    dfs1(S);
    for(int i=1;i<=n;i++)G[i].clear();
    for(int i=1;i<=m;i++)G[e[i].v].push_back(e[i].u);
    dfs2(T);
    for(int i=1;i<=n;i++)if(visq[i] && !visb[i])dfs2(i);
    for(int i=1;i<=m;i++){
    }
    for(int i=1;i<=n;i++)fa[i]=i;
    sort(e+1,e+m+1);
    ll ans=0;
    // for(int i=1;i<=n;i++)printf("%d ",check(i));
    // printf("\n");
    for(int i=1;i<=m;i++){
        int u=e[i].u,v=e[i].v,w=e[i].w;
        if(!check(u) || !check(v))continue;
        if(visq[u])u=T;
        if(visq[v])v=T;
        // printf("%d %d %d\n",u,v,w);
        int fu=find(u),fv=find(v);
        if(fu==fv){
            ans+=w;
            continue;
        }
        fa[fu]=fv;
    }
    printf("%lld\n",ans);
    return 0;
}