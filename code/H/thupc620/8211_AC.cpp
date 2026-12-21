#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int maxn = 2e6+10;

int n;
ll a[maxn];
ll f[maxn];
ll ans;

vector<int> g[maxn];
void addedge(int x,int y){
    g[x].push_back(y);
    g[y].push_back(x);
}

void dfs(int u,int fa){
    f[u]=abs(a[u]);
    ans=max(ans,2*abs(a[u]));

    for(auto v:g[u]){
        if(v==fa ) continue;
        dfs(v,u);

        ll x= f[v] + abs(a[u]-a[v]);

        ans=max(ans,x+f[u]);
        f[u]=max(f[u],x);
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

   // freopen("_.in","r",stdin);

    int t;
    cin>>t;
    while(t--){
        cin>>n;
        ans=0;

        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            addedge(x,y);
        }
        dfs(1,0);

        cout<<ans/2<<"\n";

        for(int i=1;i<=n;i++) g[i].clear();
    }

    return 0;
}