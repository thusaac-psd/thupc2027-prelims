#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5;
int T,n,a[N];
int f[N],g[N],ans;
vector<int> e[N];
void dfs(int u,int fa){
    int mf=0,cf=0,mg=0,cg=0;
    for(int v:e[u])if(v!=fa){
        dfs(v,u);
        if(f[v]>=mf)cf=mf,mf=f[v];
        else if(f[v]>cf)cf=f[v];
        if(g[v]>=mg)cg=mg,mg=g[v];
        else if(g[v]>cg)cg=g[v];
    }
    f[u]=cf,g[u]=cg;
    if(mf==cf)ans+=cf;
    if(mg==cg)ans+=cg;
    for(int v:e[u])if(v!=fa){
        if(f[v]<=cf)ans-=f[v];
        if(g[v]<=cg)ans-=g[v];
    }
    if(f[u]-g[u]<a[u]){
        int nd=a[u]-(f[u]-g[u]);
        if(nd<=mf-cf)f[u]+=nd;
        else f[u]+=nd,ans+=nd-(mf-cf);
    }else{
        int nd=(f[u]-g[u])-a[u];
        if(nd<=mg-cg)g[u]+=nd;
        else g[u]+=nd,ans+=nd-(mg-cg);
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;++i)
        cin>>a[i];
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,
        e[u].push_back(v),
        e[v].push_back(u);
    ans=0;dfs(1,0);cout<<ans<<'\n';
    for(int i=1;i<=n;++i)
        // cout<<f[i]<<' '<<g[i]<<'\n',
        a[i]=f[i]=g[i]=0,e[i].clear();
}signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(cin>>T;T;--T)solve();
    return 0;
}