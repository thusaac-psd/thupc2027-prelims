#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
#define rep(x,l,r) for(int x=l;x<=r;x++)
#define per(x,r,l) for(int x=r;x>=l;x--)
#define pb push_back
#define mp make_pair
#define all(v) v.begin(),v.end()
#define unq(v) v.erase(unique(all(v)),v.end())

const int MOD=998244353,INF=1e9;
const ll LNF=1e18;
int power(int a,int k,int mod=MOD) {  
    a%=mod,k%=mod-1; if(k<0) k+=mod-1;
    int res=1; while(k) {
        if(k&1) res=1ll*res*a%mod;
        a=1ll*a*a%mod; k>>=1;
    } return res;
}
int gcd(int x,int y) {return y?gcd(y,x%y):x;}
void add(int &x,int y) {x=(x+y>=MOD?x+y-MOD:x+y);}
void sub(int &x,int y) {x=(x>=y?x-y:x-y+MOD);}
void chkmax(int &x,int y) {x<y?x=y:0;}
void chkmin(int &x,int y) {x>y?x=y:0;}

const int N=300300;

int n,m;
int u[N],v[N],w[N];
int s,l,tag[N];

vector<int> G[N];

int vis[N];
void tp() {
    queue<int> q; while(!q.empty()) q.pop();
    rep(i,1,n) G[i].clear();
    rep(i,1,m) G[v[i]].pb(u[i]);
    rep(i,1,n) if(tag[i]) vis[i]=1,q.push(i);
    while(!q.empty()) {
        int u=q.front(); q.pop();
        for(int v:G[u]) {
            if(!vis[v]) vis[v]=1,q.push(v);
        }
    }
}
int vis2[N];
void tp2() {
    queue<int> q; while(!q.empty()) q.pop();
    rep(i,1,n) G[i].clear();
    rep(i,1,m) G[u[i]].pb(v[i]);
    vis2[s]=1,q.push(s);
    while(!q.empty()) {
        int u=q.front(); q.pop();
        for(int v:G[u]) {
            if(!vis2[v]) vis2[v]=1,q.push(v);
        }
    }
}

struct Edge {
    int u,v,w;
} e[N*4];

int fa[N];
int find(int x) {
    if(fa[x]==x) return x;
    return fa[x]=find(fa[x]);
}
void merge(int u,int v) {
    u=find(u),v=find(v);
    fa[u]=v;
}

void solve() {
    cin>>n>>m;
    rep(i,1,m) cin>>u[i]>>v[i]>>w[i];
    cin>>s>>l;
    rep(i,1,l) {
        int x; cin>>x;
        tag[x]=1;
    }
    tp(),tp2();
    // rep(i,1,n) cout<<vis[i]<<' '; cout<<'\n';
    // rep(i,1,n) cout<<vis2[i]<<' '; cout<<'\n';
    rep(i,1,n) vis[i]&=vis2[i];
    if(!vis[s]) {
        cout<<0<<'\n';
        return;
    }
    int k=0;
    rep(i,1,m) if(vis[u[i]]&&vis[v[i]])  {
        e[++k].u=u[i],e[k].v=v[i],e[k].w=w[i];
    }
    rep(i,1,m) if(tag[i]) {
        e[++k].u=i,e[k].v=0,e[k].w=INF;
    }
    e[++k].u=s,e[k].v=0,e[k].w=0;
    auto comp=[](Edge a,Edge b) {
        return a.w>b.w;
    };
    sort(e+1,e+k+1,comp);
    rep(i,0,n) fa[i]=i;
    ll ans=0;
    rep(i,1,k) {
        int u=e[i].u,v=e[i].v;
        if(find(u)==find(v)) {
            ans+=e[i].w;
        } else {
            merge(u,v);
        }
    }
    cout<<ans<<'\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    // int t; cin>>t; while(t--) solve();
    solve();
    return 0;
}