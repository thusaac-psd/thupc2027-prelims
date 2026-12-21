#include<bits/stdc++.h>
#define int long long
#define mp make_pair
#define fi first
#define se second
#define lb lower_bound
#define fr front()
#define pii pair<int,int>
#define INF 1e18 
using namespace std;

int n,a[2000005];
vector<int> t[2000005];

int f[2000005],g[2000005];
void dfs(int u,int fa){
    f[u]=max(0ll,-a[u]);g[u]=f[u];
    for(auto i:t[u]){
        if(i==fa)continue;
        dfs(i,u);
        if(f[i]>=f[u])g[u]=f[u],f[u]=f[i];
        else if(f[i]>g[u])g[u]=f[i];
        if(g[i]>=f[u])g[u]=f[u],f[u]=g[i];
        else if(g[i]>g[u])g[u]=g[i];
    }
    if(u==1){cout<<a[u]+f[u]+g[u]<<"\n";return;}
    if(a[u]>a[fa])f[u]+=a[u]-a[fa];
    if(a[u]<a[fa])g[u]-=a[fa]-a[u];
}

int T;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            t[u].push_back(v);
            t[v].push_back(u);
        }
        dfs(1,0);
        for(int i=1;i<=n;i++)t[i].clear();
    }
}