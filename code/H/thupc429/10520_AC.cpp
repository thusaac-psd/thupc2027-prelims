#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+10;
vector<pair<int,int>> edge[N];
int n,a[N],f[N],ans=0;
void dfs(int u,int fa){
    f[u]=abs(a[u]);
    for(auto [v,w]:edge[u]){
        if(v==fa) continue;
        dfs(v,u);
        ans=max(ans,f[u]+f[v]+w);
        f[u]=max(f[u],f[v]+w);
    }
}
void solve(){
    cin>>n;ans=0;
    for(int i=1;i<=n;i++){
        edge[i].clear();f[i]=0;
    }
    for(int i=1;i<=n;i++) cin>>a[i];
    if(n==1){
        cout<<abs(a[1])<<'\n';return ;
    }
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        edge[u].push_back({v,abs(a[u]-a[v])});
        edge[v].push_back({u,abs(a[u]-a[v])});
    }
    dfs(1,0);
    cout<<ans/2<<'\n';
}
signed main(){
    int T;cin>>T;
    for(int _=1;_<=T;_++) solve();
    return 0;
}
//使用的求直径代码：https://www.cnblogs.com/graytido/p/11258010.html