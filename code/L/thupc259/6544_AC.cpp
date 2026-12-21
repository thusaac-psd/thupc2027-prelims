#include<bits/stdc++.h>
#include<cassert>
#define int long long
#define lowbit(x) ((x)&(-(x)))
#define pii pair<int,int>
#define ff first
#define ss second
using namespace std;
const int N=2005,mod=1e9+7;
mt19937 rd(time(0));
vector<int>g[N],have[N];
int dis[N][N],t1[N],rt,a[N],k,tmp[N],ans,inv[N],L[N],R[N],tt[N],cc,anc[N];
void dfs(int u,int fa){
    for(int v:g[u]){
        if(v^fa) dis[rt][v]=dis[rt][u]+1,dfs(v,u);
    }
}
void dfs1(int u,int fa,int coef){
    if(u!=rt&&a[u]-a[rt]==dis[rt][u]){
        ans=(ans+coef)%mod,coef=coef*2%mod;
    }
    for(int v:g[u]){
        if(v^fa) dfs1(v,u,coef);
    }
}
int ask(int d,int l,int r){return d>=N?0:upper_bound(have[d].begin(),have[d].end(),r)-lower_bound(have[d].begin(),have[d].end(),l);}
void dfs2(int u,int fa){
    L[u]=++cc;
    if(a[u]>a[rt]||(a[u]==a[rt]&&u>rt)){
        if(a[u]-a[rt]==dis[rt][u]+k) have[dis[rt][u]].push_back(L[u]);
    }
    for(int v:g[u]){
        if(v^fa) dfs2(v,u);
    }
    R[u]=cc;
}
void dfs3(int u,int fa,int coef){
    anc[dis[u][rt]]=u;
    if(dis[rt][u]>-k&&!(k&1)) coef=coef*tt[dis[rt][u]+k/2-1]%mod;
    if(a[u]-a[rt]==dis[rt][u]+k&&(a[u]>a[rt]||(a[u]==a[rt]&&u>rt))){
        int ex=((dis[u][rt]>=-k&&!(k&1))?t1[dis[rt][u]+k/2]:1);
        ans=(ans+coef*ex)%mod;
    }
    int mul=1,pre=1;
    for(int v:g[u]){
        if(v^fa) tmp[v]=(((k&1)||u==rt)?0:ask(dis[rt][u]-k/2,L[v],R[v]))+1,mul=mul*tmp[v]%mod;
    }
    for(int v:g[u]){
        if(v^fa){
            t1[dis[u][rt]]=pre;
            tt[dis[u][rt]]=mul*inv[tmp[v]]%mod,dfs3(v,u,coef);
            pre=pre*tmp[v]%mod;
        }
    }
}
void solve(){
    int n;cin>>n>>k;ans=n;
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=2;i<=n;i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v),g[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        rt=i,dfs(i,0);
    }
    for(int i=1;i<=n;i++) cin>>a[i];
    if(k>0){
        for(int i=1;i<=n;i++){
            for(int j=1;j<i;j++) ans+=(abs(a[i]-a[j])==dis[i][j]+k);
        }
        cout<<ans<<"\n";
        return;
    }
    if(k==0){
        for(int i=1;i<=n;i++){
            rt=i,dfs1(i,0,1);
        }
        cout<<ans<<"\n";
        return;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++) have[j].clear();
        rt=i,cc=0,dfs2(i,0);
        dfs3(i,0,1);
    }
    cout<<ans<<"\n";
}
signed main(){
    #ifdef LOCAL
    assert(freopen("homa.in","r",stdin));
    assert(freopen("homa.out","w",stdout));
    #endif
    ios::sync_with_stdio(false),cin.tie(NULL),cout.tie(0);
    int T=1e5;cin>>T;inv[1]=1;
    for(int i=2;i<N;i++) inv[i]=inv[mod%i]*(mod-mod/i)%mod;
    while(T--) solve();
    return 0;
}