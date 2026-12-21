#include<bits/stdc++.h>
#define N 2000005
#define ll long long 
using namespace std;
int n,deg[N];
ll w[N];
vector<int> e[N];
ll mx,f[N];
void dfs(int x,int fa){
    ll a=0,b=0;
    for(auto v:e[x]){
        if(v==fa) continue;
        dfs(v,x);
        ll va=f[v]+abs(w[x]-w[v]);
        if(va>a) b=a,a=va;
        else if(va>b) b=va;
    }
    f[x]=a;
    f[x]=max(f[x],abs(w[x]));
    mx=max(mx,a+b);
    mx=max(mx,f[x]+abs(w[x]));
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>w[i];
    for(int i=1;i<n;++i){
        int u,v; cin>>u>>v;
        e[u].push_back(v),e[v].push_back(u);
        ++deg[u],++deg[v];
    }
    mx=0;
    dfs(1,0);
    cout<<(mx+1)/2<<'\n';
}
void clear(){
    for(int i=1;i<=n;++i) deg[i]=0,e[i].clear();
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T; cin>>T;
    while(T--){
        solve();
        clear();
    }
    return 0;
}