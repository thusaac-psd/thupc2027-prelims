#include<bits/stdc++.h>
#define ll long long
#define db long double
#define pa pair<int,int>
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
  if(yaojia[u]<=jianshao&&yaojian[u]<=zengjia){
    return 0;
  }
    ll ans=0;
    // cerr<<u<<" "<<fa<<" "<<ans<<" "<<zengjia<<" "<<jianshao<<"\n";
    if(a[u]<0){//yaojian;
        ll bunengshao=max(yaojia[u]-jianshao,yaojian[u]-zengjia);
        bunengshao=min(bunengshao,-a[u]);bunengshao=max(bunengshao,0ll);
        ll shao=(-a[u])-bunengshao;
        jianshao+=bunengshao;
        ans+=bunengshao;
        assert(zengjia>=shao);
        if(zengjia>=shao)zengjia-=shao;
    }
    else {//yaojia
        ll bunengduo=max(yaojian[u]-zengjia,yaojia[u]-jianshao);
        bunengduo=min(bunengduo,a[u]);bunengduo=max(bunengduo,0ll);
        ll duo=(a[u])-bunengduo;
        zengjia+=bunengduo;
        ans+=bunengduo;
        assert(jianshao>=duo);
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
    ll l=0,r=1e16,ans=0;
    while(l<=r){
        ll mid=(l+r)>>1;
        if(suan(mid)<suan(mid+1)){
            ans=mid;
            r=mid-1;
        }
        else l=mid+1;
    }
    printf("%lld\n",suan(ans));
    return;
}
int main(){
    int T;scanf("%d",&T);
    while(T--){
        solve();
    }
    return 0;
}
