// clang-format off
#include<bits/stdc++.h>
#define int long long
#define all(x) x.begin(),x.end()
#define pb push_back
#define mkp make_pair
#define dbg cerr<<"LINE "<<__LINE__<<":"
using namespace std;
typedef long long ll; const ll linf=1e18;
constexpr int N=1000009,inf=1e9,mod=998244353;
int n,m;
int p[N];
int fl(int x){
    if(p[x]==x) return x;
    return p[x]=fl(p[x]);
}
vector<int> to[N],rev[N];
void solve(){
    cin>>n>>m;
    vector<array<int,3> > e;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        to[u].pb(v);
        rev[v].pb(u);
        e.pb({u,v,w});
    }
    int s,l;
    vector<bool> ts(n+1);
    cin>>s>>l; 
    vector<int> ed;
    for(int i=1;i<=l;i++){
        int x; cin>>x;
        ed.pb(x);
        ts[x]=1;
    }
    vector<int> vis(n+1),vis2(n+1);
    queue<int> q; q.push(s);
    while(!q.empty()){
        int u=q.front(); q.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto v:to[u]){
            if(!vis[v]) q.push(v);
        }
    }
    for(int i=1;i<=l;i++) q.push(ed[i-1]);
    while(!q.empty()){
        int u=q.front(); q.pop();
        if(vis2[u]) continue;
        vis2[u]=1;
        for(auto v:rev[u]) if(!vis2[v]) q.push(v);
    }
    ll ans=0;
    vector<array<int,3> >e2;
    for(auto o:e){
        if(vis[o[0]]&&vis2[o[1]]){
            ans+=o[2];
            // cerr<<o[0]<<" "<<o[1]<<" "<<o[2]<<"\n";
            e2.pb({o[2],ts[o[0]]?n+1:o[0],ts[o[1]]?n+1:o[1]});
        }
    }
    sort(all(e2)); reverse(all(e2));
    for(int i=1;i<=n+1;i++) p[i]=i;
    for(auto [w,u,v]:e2){
        // if(u==v) 
        int fu=fl(u),fv=fl(v);
        if(fu==fv) continue;
        p[fu]=fv;
        ans-=w;
    }
    cout<<ans<<"\n";
}
signed main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    //int _; cin>>_; while(_--)
    solve();
    return 0;
}