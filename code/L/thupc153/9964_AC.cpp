#include <bits/stdc++.h>
#define rep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i <= i##ABRACADABRA; i++)
#define drep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i >= i##ABRACADABRA; i--)
using namespace std;
using ll = long long;
constexpr ll mod=1e9+7;

int n,k,X,dis[2010][2010],a[2010],cnt[2010],stk[2010],top;
ll ans,dp[2010];
vector<int>G[2010];
void dfsd(int u,int p,int x,int d){
  dis[u][x]=d;
  for (auto v:G[u])if (v^p)dfsd(v,u,x,d+1);
}
void dfs(int u,int p){
  stk[++top]=u;
  bool ok=a[u]>a[X]||(a[u]==a[X]&&u>X);
  // cout<<u<<' '<<X<<' '<<ok<<'\n';
  ok&=top-1==a[u]-a[X]+2*k;
  if (ok&&k)++cnt[stk[top-k+1]];
  ll f[2]={1,1};
  for (auto v:G[u])if (v^p){
    dfs(v,u);
    ll g[2]={f[0],f[1]};
    f[1]=(g[1]*(1+cnt[v])+g[0]*(dp[v]-1))%mod;
    f[0]=g[0]*(1+cnt[v])%mod;
  }
  if (ok&&!k)(f[1]*=2)%=mod;
  dp[u]=f[1];
  // cout<<"@@ "<<u<<' '<<ok<<' '<<dp[u]<<'\n';
  --top;
}
void sol(int _){
  X=_;
  rep(i,0,n+1)cnt[i]=0,dp[i]=0;
  dfs(X,0);
  (ans+=dp[X])%=mod;
  // cout<<X<<' '<<dp[X]<<'\n';
}

void solve(){
  scanf("%d%d",&n,&k);
  rep(i,0,n+1)rep(j,0,n+1)dis[i][j]=0;
  rep(i,0,n+1)G[i]={};
  rep(i,1,n-1){
    int u,v;
    scanf("%d%d",&u,&v);
    G[u].push_back(v);
    G[v].push_back(u);
  }
  rep(i,1,n)dfsd(i,0,i,0);
  rep(i,1,n)scanf("%d",&a[i]);
  if (k%2||k>0){
    ans=n;
    rep(i,1,n)rep(j,i+1,n)if (abs(a[i]-a[j])==dis[i][j]+k)++ans;
    printf("%lld\n",ans);
    return ;
  }
  k=-k/2,ans=0;
  rep(i,1,n)sol(i);
  printf("%lld\n",ans);
}

int main() {
  int tt;
  scanf("%d",&tt);
  while (tt--)solve();
  return 0;
}