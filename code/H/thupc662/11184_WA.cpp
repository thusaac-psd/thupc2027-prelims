#include <bits/stdc++.h>
using namespace std;
#define ll long long
vector<int> b[2010000];
ll mx1[2010000],mx2[2010000],a[2010000];
int fa[2010000];
void dfs(int u,int from)
{
    
    fa[u]=from;
    for (auto v:b[u]){
        if (v==from) continue;
        dfs(v,u);
        int M=mx1[v]+max(a[v]-a[u],0ll);
        //cout<<u<<' '<<v<<' '<<M<<'\n';
        if (mx1[u]<M) {
            mx2[u]=mx1[u];
            mx1[u]=M;
        }
        else if (mx2[u]<M) mx2[u]=M;
        //cout<<666<<' '<<mx1[v]+min(a[v]-a[u],0ll)<<'\n';
        mx2[u]=max(mx2[u],mx2[v]+min(a[v]-a[u],0ll));
    }
    mx1[u]=max(-a[u],mx1[u]);
    mx2[u]=max(-a[u],mx2[u]);
}
ll f[2010000];
ll ans=0;
void getans(int u,int from)
{
    //cout<<u<<' '<<f[u]<<' '<<mx2[u]<<' '<<mx1[u]<<' '<<'\n';
    ans+=max(0ll,f[u]-f[fa[u]]);
    ans+=max(0ll,f[u]+a[u]-f[fa[u]]-a[fa[u]]);
    for (auto v:b[u]){
        if (v==from) continue;
        int X=f[u],Y=f[u]+a[u]-a[v];
        if (X>Y) swap(X,Y);
        if (mx2[v]>=X&&mx2[v]<=Y) f[v]=mx2[v];
        else if (mx1[v]>=X&&mx1[v]<=Y) f[v]=mx1[v];
        else{
            if(X>mx1[v]) f[v]=mx1[v];
            else f[v]=mx2[v];
        }
        getans(v,u);
    }
}
void solve()
{
    int n;
    cin>>n;
    for (int i=1;i<=n;i++) cin>>a[i];
    for (int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        b[u].push_back(v);
        b[v].push_back(u);
    }
    dfs(1,0);
    f[1]=mx2[1];
    getans(1,0);
    cout<<ans<<'\n';
    for (int i=1;i<=n;i++){
        fa[i]=f[i]=a[i]=mx1[i]=mx2[i]=0;
        b[i].clear();
    }
    ans=0;
    return ;
}
signed main()
{
    int T;
    cin>>T;
    while (T--){
        solve();
    }
}