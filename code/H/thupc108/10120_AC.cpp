#include<bits/stdc++.h>
using namespace std;
constexpr int N=2e6+5;
vector<int> e[N];
int n;
typedef long long ll;
ll a[N],f[N],g[N],h[N];
// f: maxnegsum
// g: max(pos-neg)
void dfs1(int p,int fa){
    f[p]=g[p]=0;
    if(fa&&e[p].size()==1) f[p]=max(0ll,-a[p]);
    ll w=0;
    for(auto x:e[p])if(x!=fa){
        dfs1(x,p);ll w=f[x]+max(0ll,a[x]-a[p]);
        if(w>=f[p]) g[p]=f[p],f[p]=w;
        else if(w>=g[p]) g[p]=w;
        // h[p]+=h[x];
        g[p]=max(g[p],g[x]+a[x]-a[p]); 
    }
    // cout<<p<<' '<<fa<<' '<<f[p]<<' '<<g[p]<<'\n';
}
ll ans;
typedef pair<ll,ll> pll;
#define fi first
#define se second
inline pll max(pll a,pll b){return {max(a.fi,b.fi),max(min(a.fi,b.fi),max(a.se,b.se))};}
void dfs2(int p,int fa){
    int w=e[p].size();
    ll mx=0,smx=0,ch=0;
    for(auto x:e[p]){
        ll w=f[x]+max(0ll,a[x]-a[p]);
        if(w>=mx) smx=mx,mx=w,ch=g[x]+a[x]-a[p];
        else if(w>=smx) smx=w;
        // cout<<x<<' '<<p<<' '<<w<<' '<<g[x]+a[x]-a[p]<<'\n';
    }smx=max(smx,max(0ll,-a[p]));
    ans=min(ans,smx+abs(a[p]+smx)+max(0ll,ch-smx)+max(0ll,mx-smx));
    // cout<<p<<' '<<fa<<' '<<ans<<' '<<mx<<' '<<smx<<' '<<ch<<'\n';
    vector<pll> pref(w+1),nxtf(w+1);pref[0]={0,0};nxtf[w]={0,0};
    for(int i=1,x;i<=w;i++) x=e[p][i-1],pref[i]=max(pref[i-1],{f[x]+max(0ll,a[x]-a[p]),0});
    for(int i=w-1,x;i>=0;i--) x=e[p][i],nxtf[i]=max(nxtf[i+1],{f[x]+max(0ll,a[x]-a[p]),0});
    vector<ll> preg(w+1),nxtg(w+1);preg[0]=0;nxtg[w]=0;
    for(int i=1,x;i<=w;i++) x=e[p][i-1],preg[i]=max(preg[i-1],g[x]+a[x]-a[p]);
    for(int i=w-1,x;i>=0;i--) x=e[p][i],nxtg[i]=max(nxtg[i+1],g[x]+a[x]-a[p]);
    for(int i=0;i<w;i++){
        int x=e[p][i];
        if(x==fa) continue;
        auto w=max(pref[i],nxtf[i+1]);
        f[p]=w.fi;
        g[p]=max({preg[i],nxtg[i+1],w.se});
        if(e[p].size()==1) f[p]=max(0ll,-a[p]);
        dfs2(x,p);
    }
}
inline void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i],a[i]=-a[i],e[i].clear();
    for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
    dfs1(1,0);ans=1e18;
    // cout<<"|||PROCESS|||"<<'\n';
    dfs2(1,0);
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T;cin>>T;
    while(T--) solve();
}