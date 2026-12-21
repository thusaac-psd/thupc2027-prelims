#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2000200;
vector<int> G[N];
int n;
ll a[N],ans;
ll f[N];
void dfs(int u,int fa){
    vector<ll> A,B; 
    f[u]=llabs(a[u]);
    ans=max(ans,f[u]*2);
    for(auto v:G[u]){
        if(v==fa)continue;
        dfs(v,u);
        ans=max(ans,f[u]+f[v]+llabs(a[u]-a[v]));
        f[u]=max(f[u],f[v]+llabs(a[u]-a[v]));
    }
}
void Solve(){
    cin>>n;
    for(int i=1;i<=n;++i){
        G[i].clear();
        f[i]=0;
    }
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    cout<<ans/2<<'\n';
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)Solve();
    return 0;
}