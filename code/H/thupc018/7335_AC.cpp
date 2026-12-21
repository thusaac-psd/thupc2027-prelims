#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ui unsigned int
#define ull unsigned long long
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
const int N=2e6+5;
int T;
int n;
int a[N];
basic_string<int> e[N];
ll ans;
ll dis[N];
ll f[N],g[N];
void dfs(int u,int pr){
  f[u]=dis[u]+abs(a[u]);
  g[u]=abs(a[u]*2);
  for(int v:e[u]) if(v!=pr){
    dis[v]=dis[u]+abs(a[u]-a[v]);
    dfs(v,u);
    g[u]=max({g[u],f[u]+f[v]-2*dis[u],g[v]});
    f[u]=max(f[u],f[v]);
  }
}
int main(){
  ios::sync_with_stdio(0);
  cin.tie(0),cout.tie(0);
  cin>>T;
  while(T--){
    cin>>n;
    rep(u,1,n) e[u].clear();
    rep(u,1,n) cin>>a[u];
    rep(i,2,n){
      int u,v;
      cin>>u>>v;
      e[u]+=v,e[v]+=u;
    }
    dfs(1,0);
    cout<<g[1]/2<<'\n';
  }
  return 0;
}