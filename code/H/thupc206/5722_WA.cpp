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
int a[N];
vector<int>g[N];
ll jia[N],jian[N],daijia[N];
void dfs(int u,int fa){
    vector<ll>zengjia;
    vector<ll>jianshao;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
        daijia[u]+=daijia[v];
        zengjia.push_back(jia[v]);
        jianshao.push_back(jian[v]);
    }
    sort(zengjia.begin(),zengjia.end());
    sort(jianshao.begin(),jianshao.end());
    if(zengjia.empty()){
        daijia[u]=abs(a[u]);
        if(a[u]<0)jian[u]=-a[u];
        else jia[u]=a[u];
    }
    else {
        ll kejian=0,kejia=0;
        int siz=zengjia.size();
        if(siz==1){
            kejia=zengjia.back();
            kejian=jianshao.back();
        }
        else {
            kejia=zengjia[siz-1]-zengjia[siz-2];
            kejian=jianshao[siz-1]-jianshao[siz-2];
        }
        for(int i=0;i<=siz-2;i++){
            daijia[u]-=zengjia[i];
            daijia[u]-=jianshao[i];
        }
        ll xianzaijia=zengjia.back();
        ll xianzaijian=jianshao.back();
        ll now=xianzaijia-xianzaijian;
        if(now==a[u]){}
        else if(now<a[u]){
            ll yaoshaojian=a[u]-now;
            if(yaoshaojian<=kejian){
                xianzaijian-=yaoshaojian;
            }
            else {
                xianzaijian-=kejian;
                xianzaijia+=yaoshaojian-kejian;
                daijia[u]+=yaoshaojian-kejian;
            }
        }
        else {
            ll yaoshaojia=now-a[u];
            if(yaoshaojia<=kejia){
                xianzaijia-=yaoshaojia;
            }
            else {
                xianzaijia-=kejia;
                xianzaijian+=yaoshaojia-kejia;
                daijia[u]+=yaoshaojia-kejia;
            }
        }
        jia[u]=xianzaijia;
        jian[u]=xianzaijian;
    }
    // printf("%d %lld %lld %lld\n",u,jia[u],jian[u],daijia[u]);
    return;
}
void solve(){
    int n;scanf("%d",&n);
    for(int i=1;i<=n;i++){
        daijia[i]=jian[i]=jia[i]=0;
    }
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<=n;i++)scanf("%d",&a[i]);
    for(int i=1;i<=n;i++)a[i]=-a[i];
    for(int i=1;i<n;i++){
        int u,v;scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    printf("%lld\n",daijia[1]);
    return;
}
int main(){
    int T;scanf("%d",&T);
    while(T--){
        solve();
    }
    return 0;
}
