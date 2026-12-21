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
    for(int v:g[u]){
        if(v==fa)continue;
        dfsinit(v,u);
        yaojia[u]+=yaojia[v];
        yaojian[u]+=yaojian[v];
    }
    a[u]-=a[fa];
    if(a[u]<0)yaojian[u]+=-a[u];
    else yaojia[u]+=a[u];
    return;
}
ll dfs(int u,int fa,ll zengjia,ll jianshao){
    ll ans=0;
    if(a[u]<0){//yaojian;
        ll shao=-a[u];
        if(yaojia[u]<=jianshao){
            if(zengjia>=shao)zengjia-=shao;
            else {
                ans+=shao-zengjia;
                jianshao+=shao-zengjia;
                zengjia=0;
            }
        }
        else {
            ll xinzeng=min(shao,yaojia[u]-jianshao);
            shao=shao-xinzeng;
            ans+=xinzeng;jianshao+=xinzeng;
            if(zengjia>=shao)zengjia-=shao;
            else {
                ans+=shao-zengjia;
                jianshao+=shao-zengjia;
                zengjia=0;
            }
        }
    }
    else {//yaojia
        ll duo=a[u];
        if(yaojian[u]<=zengjia){
            if(jianshao>=duo)jianshao-=duo;
            else {
                ans+=duo-jianshao;
                zengjia+=duo-jianshao;
                jianshao=0;
            }
        }
        else {
            ll xinzeng=min(duo,yaojian[u]-zengjia);
            duo=duo-xinzeng;
            ans+=xinzeng;zengjia+=xinzeng;
            if(jianshao>=duo)jianshao-=duo;
            else {
                ans+=duo-jianshao;
                zengjia+=duo-jianshao;
                jianshao=0;
            }
        }
    }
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
    ll l=0,r=1e18,ans=0;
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
