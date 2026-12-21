#include<bits/stdc++.h>
#define ll long long
#define db long double
#define pa pair<ll,ll>
#define pa2 pair<int,pair<int,int> >
#define fi first
#define se second 
#define re register
#define p2 (p<<1)
#define p3 ((p<<1)|1)
#define pb emplace_back
#define bc __builtin_popcount
#define suiji mt19937 rd(chrono::steady_clock::now().time_since_epoch().count());
#define N 2000050
using namespace std;
vector<int>g[N];
ll a[N];
ll yaojia[N],yaojian[N];
void dfsinit(int u,int fa){
    yaojia[u]=yaojian[u]=0;
    ll maxnjia=0,maxnjian=0;
    for(int v:g[u]){
        if(v==fa)continue;
        dfsinit(v,u);
        maxnjia=max(maxnjia,yaojia[v]);
        maxnjian=max(maxnjian,yaojian[v]);
    }
    yaojian[u]=maxnjian;yaojia[u]=maxnjia;
    a[u]-=a[fa];
    if(a[u]<0)yaojian[u]+=-a[u];
    else yaojia[u]+=a[u];
    return;
}
ll dfs(int u,int fa,ll zengjia,ll jianshao){
    ll ans=0;
    // cerr<<u<<" "<<fa<<" "<<ans<<" "<<zengjia<<" "<<jianshao<<"\n";
    if(a[u]<0){//yaojian;
        ll bunengshao=max(yaojia[u]-jianshao,yaojian[u]-zengjia);
        bunengshao=min(bunengshao,-a[u]);bunengshao=max(bunengshao,0ll);
        ll shao=(-a[u])-bunengshao;
        jianshao+=bunengshao;
        ans+=bunengshao;
        // assert(zengjia>=shao);
        if(zengjia>=shao)zengjia-=shao;
    }
    else {//yaojia
        ll bunengduo=max(yaojian[u]-zengjia,yaojia[u]-jianshao);
        bunengduo=min(bunengduo,a[u]);bunengduo=max(bunengduo,0ll);
        ll duo=(a[u])-bunengduo;
        zengjia+=bunengduo;
        ans+=bunengduo;
        // assert(jianshao>=duo);
        if(jianshao>=duo)jianshao-=duo;
    }
    // cerr<<u<<" "<<fa<<" "<<ans<<" "<<zengjia<<" "<<jianshao<<"\n";
    for(int v:g[u]){
        if(v==fa)continue;
        ans+=dfs(v,u,zengjia,jianshao);
    }
    return ans;
}
ll suan(ll mid){
    ll zengjia=mid,jianshao=mid;
    if(a[1]<0)jianshao+=(-a[1]);
    else zengjia+=a[1];
    ll ans=zengjia+jianshao;
    for(int v:g[1]){
        ans+=dfs(v,1,zengjia,jianshao);
    }
    return ans;
}
namespace fib_search {
    ll g(ll mid){return -suan(mid);}
  using u64 = unsigned long long;

  static constexpr int kL = 93;

  u64 f[kL];

  constexpr void fib_search() {
    f[0] = f[1] = 1;
    for (int i = 2; i < kL; ++i) {
      f[i] = f[i - 1] + f[i - 2];
    }
  }
  auto find_max(ll l, ll r) {
    if (r - l <= 2) {
      auto ans = make_pair(g(l), l);
      for (ll i = l + 1; i <= r; ++i) {
        ans = max(ans, make_pair(g(i), i));
      }
      return ans;
    }
    int k = lower_bound(f, f + kL, r - l) - f;
    ll m0 = l + f[k - 2], m1 = l + f[k - 1];
    for (auto v0 = g(m0), v1 = g(m1);;) {
      if (v0 > v1) {
        r = m1;
        if (r - l <= 2) {
          return max(make_pair(g(l), l), make_pair(v0, m0));
        }
        m1 = m0, v1 = v0, --k, v0 = g(m0 = l + f[k - 2]);
      } else {
        l = m0;
        if (r - l <= 2) {
          return max(make_pair(g(r), r), make_pair(v1, m1));
        }
        if (r - l <= f[k - 2]) {
          k -= 2, v0 = g(m0 = l + f[k - 2]);
        } else {
          m0 = m1, v0 = v1, --k, v1 = g(m1 = l + f[k - 1]);
        }
      }
    }
  }
};
void solve(){
    int n;scanf("%d",&n);
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
    for(int i=1;i<n;i++){
        int u,v;scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfsinit(1,0);
    // for(int i=1;i<=n;i++)cerr<<a[i]<<" ";
    // cerr<<"\n";
    // cerr<<suan(0);
    // return ;
    // for(int i=0;i<=10;i++)cerr<<suan(i)<<" ";
    // cerr<<"\n";
    pa ans=fib_search::find_max(0,1e16);
    printf("%lld\n",-ans.fi);
    return;
}

int main(){
    fib_search::fib_search();
    int T;scanf("%d",&T);
    while(T--){
        solve();
    }
    return 0;
}
