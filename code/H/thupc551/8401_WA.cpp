#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2000200;
vector<int> G[N];
int n;
ll a[N],ans;
ll f[N],g[N];
void dfs(int u,int fa){
    vector<ll> A,B; 
    for(auto v:G[u]){
        if(v==fa)continue;
        dfs(v,u);
        A.push_back(f[v]);
        B.push_back(g[v]);
    }
    sort(A.begin(),A.end(),greater<ll>());
    sort(B.begin(),B.end(),greater<ll>());
    ll ta=0,tb=0;
    if(A.size()>=2){
        ta=A[0]-A[1];
        f[u]=A[1];
    }
    else if(A.size()==1){
        ta=A[0];
    }
    if(B.size()>=2){
        tb=B[0]-B[1];
        g[u]=B[1];
    }
    else if(B.size()==1){
        tb=B[0];
    }
    ll d=a[u]-(f[u]-g[u]);
    if(d>=0){
        f[u]+=d;
        ta=max(ta-d,0LL);
    }
    else{
        d=-d;
        g[u]+=d;
        tb=max(tb-d,0LL);
    }
    ans+=ta+tb;
}
void Solve(){
    cin>>n;
    for(int i=1;i<=n;++i){
        G[i].clear();
        f[i]=g[i]=0;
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
    cout<<ans+f[1]+g[1]<<'\n';
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)Solve();
    return 0;
}