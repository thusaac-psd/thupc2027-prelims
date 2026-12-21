#include<bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
typedef pair<int,ll> pil;
typedef pair<ll,ll> pll;
template<typename T>
void chkmin(T &x,const T &y){x=min(x,y);}
template<typename T>
void chkmax(T &x,const T &y){x=max(x,y);}
const int inf=0x3f3f3f3f;
const ll infll=0x3f3f3f3f3f3f3f3f;
const int MOD=998244353;
void add(int &x,int y){
    x+=y;
    if(x>=MOD) x-=MOD;
}
int add2(int x,int y){
    add(x,y);
    return x;
}
int qpow(int a,ll b){
    int mul=1;
    for(;b;b>>=1,a=(ll)a*a%MOD) if(b&1) mul=(ll)mul*a%MOD;
    return mul;
}
const int N=300005;
int n,m;
struct Edge{
    int u,v,vis,vis2;
    ll w;
};
vector<Edge> es;
vector<int> G[N];
int s,t,vis[N],vise[N];
void dfs(int s){
    if(vis[s]) return;
    vis[s]=1;
    for(auto e:G[s]){
        auto &[u,v,vs,vs2,w]=es[e];
        vs=1;
        if(u==s) dfs(v);
    }
}
void dfs2(int s){
    if(vis[s]) return;
    vis[s]=1;
    for(auto e:G[s]){
        auto &[u,v,vs,vs2,w]=es[e];
        vs2=1;
        if(v==s) dfs2(u);
    }
}
int fa[N],sz[N];
int find(int x){
    if(fa[x]==x) return x;
    return fa[x]=find(fa[x]);
}
void merge(int x,int y){
    if(sz[x]<sz[y]) swap(x,y);
    fa[y]=x,sz[x]+=sz[y];
}
void __INIT__(){}
void __SOLVE__(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;i++){
        int u,v;
        ll w;
        scanf("%d%d%lld",&u,&v,&w);
        G[u].pb(es.size()),G[v].pb(es.size());
        es.pb({u,v,0,0,w});
    }
    t=++n;
    int k;
    scanf("%d%d",&s,&k);
    for(int i=1;i<=k;i++){
        int q;
        scanf("%d",&q);
        G[t].pb(es.size()),G[q].pb(es.size());
        es.pb({q,t,0,0,inf});
    }
    dfs(s);
    memset(vis,0,sizeof(vis));
    dfs2(t);
    sort(es.begin(),es.end(),[&](Edge x,Edge y){return x.w>y.w;});
    for(int i=1;i<=n;i++) fa[i]=i,sz[i]=1;
    ll ans=0;
    for(auto [u,v,vs,vs2,w]:es){
        if(!vs||!vs2) continue;
        if(find(u)==find(v)) ans+=w;
        else merge(find(u),find(v));
    }
    printf("%lld\n",ans);
}
int main(){
    int T=1;
    // scanf("%d",&T);
    __INIT__();
    while(T--) __SOLVE__();
    return 0;
}