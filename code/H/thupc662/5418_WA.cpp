#include <bits/stdc++.h>
using namespace std;
#define ll long long
vector<int> b[2010000];
ll f[2010000],a[2010000];
int fa[2010000];
void dfs(int u,int from)
{
    fa[u]=from;
    ll mx1=0,mx2=0;
    for (auto v:b[u]){
        if (v==from) continue;
        dfs(v,u);
        if (mx1<f[v]+a[v]-a[u]) {
            mx2=mx1;
            mx1=f[v]+a[v]-a[u];
        }
        else if (mx2<f[v]+a[v]-a[u]) mx2=f[v]+a[v]-a[u];
        if (mx1<f[v]) {
            mx2=mx1;
            mx1=f[v];
        }
        else if (mx2<f[v]) mx2=f[v];
    }
    f[u]=max(-a[u],mx2);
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
    ll ans=0;
    for (int i=1;i<=n;i++){
        ans+=max(0ll,f[i]-f[fa[i]]);
        ans+=max(0ll,f[i]+a[i]-f[fa[i]]-a[fa[i]]);
    }
    cout<<ans<<'\n';
    for (int i=1;i<=n;i++){
        fa[i]=f[i]=a[i]=0;
        b[i].clear();
    }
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