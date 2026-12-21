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

const int N=2002000;

int n;
ll a[N];
vector<int> G[N];

ll ans=0;
ll f[N],g[N];
void dfs(int u,int fa) {
    vector<ll> rf(0),rg(0);
    for(int v:G[u]) if(v!=fa) {
        dfs(v,u);
        rf.pb(f[v]),rg.pb(g[v]);
    }
    rep(i,0,2) rf.pb(0),rg.pb(0);
    sort(all(rf)),reverse(all(rf));
    sort(all(rg)),reverse(all(rg));
    f[u]=rf[1],g[u]=rg[1];
    if(f[u]-g[u]<a[u]) f[u]=a[u]+g[u];
    else g[u]=f[u]-a[u];
    for(int v:G[u]) if(v!=fa) {
        if(f[v]>f[u]) ans+=f[v]-f[u];
        if(g[v]>g[u]) ans+=g[v]-g[u];
    }
}

void solve() {
    cin>>n;
    rep(i,1,n) G[i].clear();
    rep(i,1,n) cin>>a[i];
    rep(i,1,n-1) {
        int u,v; cin>>u>>v;
        G[u].pb(v),G[v].pb(u);
    }
    ans=0;
    dfs(1,0);
    ans+=f[1]+g[1];
    cout<<ans<<'\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int t; cin>>t; while(t--) solve();
    return 0;
}