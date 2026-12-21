#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define pb push_back
const int N=2e6+10;
const int INF=1e18;
int TT;
int n;
int a[N];
int fa[N],son[N],f[N],g[N],pf[N],pg[N],sf[N],sg[N],F[N],G[N],mf[N],mg[N];
vector<int>GG[N],T[N];
int ans;

void DFS(int u){
    f[u]=g[u]=0;
    for(auto v : GG[u]){
        if(v==fa[u]) continue;
        fa[v]=u; DFS(v); f[u]=max(f[u],f[v]); g[u]=max(g[u],g[v]);
    }
    mf[u]=f[u]; mg[u]=g[u];
    int d=f[u]-g[u]+a[u];
    if(d>0) g[u]+=d;
    else f[u]-=d;
    //cerr<<"F: "<<u<<" "<<f[u]<<" "<<g[u]<<endl;
}

void DFS2(int u){
    int ff=max(mf[u],F[u]),gg=max(mg[u],G[u]); 
    int d=ff-gg+a[u];
    ans=min(ans,ff+gg+abs(d));
    //cerr<<"U: "<<u<<" "<<F[u]<<" "<<G[u]<<" "<<ff<<" "<<gg<<" "<<d<<" "<<ans<<endl;
    for(auto v : GG[u]){
        if(v==fa[u]) continue;
        F[v]=max(F[u],max(pf[v],sf[v]));
        G[v]=max(G[u],max(pg[v],sg[v]));
        //cerr<<"V: "<<F[v]<<" "<<G[v]<<endl;
        int d=F[v]-G[v]+a[u];
        if(d>0) G[v]+=d;
        else F[v]-=d;
        ans=min(ans,max(F[v],f[v])+max(G[v],g[v]));
        DFS2(v);
    }
}

void Solve(){
    ans=INF;
    scanf("%lld",&n);
    for(int i=1;i<=n;i++) GG[i].clear();
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    int u,v;
    for(int i=1;i<n;i++){
        scanf("%lld%lld",&u,&v);
        GG[u].pb(v); GG[v].pb(u);
    }
    DFS(1);
    for(int u=1;u<=n;u++){
        T[u].clear(); son[u]=0;
        for(auto v : GG[u]) if(v!=fa[u]) T[u].pb(v),son[u]++;
        int m1=0,m2=0;
        for(auto v : T[u]){
            pf[v]=m1; m1=max(m1,f[v]);
            pg[v]=m2; m2=max(m2,g[v]);
        }
        m1=m2=0;
        for(int i=son[u]-1;i>=0;i--){
            int v=T[u][i];
            sf[v]=m1; m1=max(m1,f[v]);
            sg[v]=m2; m2=max(m2,g[v]);
        }
    }
    //for(int i=1;i<=n;i++) cerr<<"UU: "<<i<<" "<<max(sf[i],pf[i])<<" "<<max(sg[i],pg[i])<<endl;
    F[1]=G[1]=0;
    DFS2(1);
    printf("%lld\n",ans);
}

signed main(){
    //freopen("in.in","r",stdin);
    //freopen("1.out","w",stdout);
    scanf("%lld",&TT);
    while(TT--) Solve();
    return 0;
}