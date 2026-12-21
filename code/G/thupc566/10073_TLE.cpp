#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
using lint=long long;
class dsu{
private:
    vector<int> f;
public:
    auto findset(int u)->int{
        return f[u]==u?u:f[u]=findset(f[u]);
    }
    auto merge(int u,int v){
        f[findset(u)]=findset(v);
    }
    dsu(int _n):f(_n){
        iota(f.begin(),f.end(),0);
    }
};
int main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    int n,m;cin>>n>>m;
    vector<tuple<lint,int,int>> es(m);
    for(auto&[w,u,v]:es) cin>>u>>v>>w,--u,--v;
    int s,l;cin>>s>>l;--s;
    vector<int> q(l);
    for(auto&x:q) cin>>x,--x;
    vector<vector<int>> gr(n),rgr(n);
    for(auto&[w,u,v]:es) gr[u].emplace_back(v),rgr[v].emplace_back(u);
    auto bfs=[&](auto&g,vector<int>&vis,vector<int> p){
        queue<int> qx;
        for(auto&x:p) qx.emplace(x);
        while(!qx.empty()){
            const auto u=qx.front();qx.pop();
            vis[u]=true;
            for(auto&i:g[u]) if(!vis[i]) qx.emplace(i);
        }
    };
    vector<int> vis(n),rvis(n);
    bfs(gr,vis,{s});
    bfs(rgr,rvis,q);
    vector<tuple<lint,int,int>> nes;
    for(auto&[w,u,v]:es) if(vis[u]&&rvis[v]) nes.emplace_back(w,u,v);
    sort(nes.begin(),nes.end(),greater<void>());
    dsu qwq(n);
    rep(i,0,l-1) qwq.merge(q[i],q[i+1]);
    auto ans=0ll;
    for(auto&[w,u,v]:nes){
        if(qwq.findset(u)==qwq.findset(v)){
            ans+=w;
        }else{
            qwq.merge(u,v);
        }
    }
    cout<<ans<<'\n';
    return 0;
}
