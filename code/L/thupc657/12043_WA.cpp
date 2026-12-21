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

const int MOD=1e9+7,INF=1e9;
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

const int N=2020;

int n,k;
int a[N];
vector<int> G[N];

int d[N][N];
void dfs0(int u,int fa,int rt,int len) {
    if(d[rt][u]!=-1) return;
    d[rt][u]=len;
    for(int v:G[u]) dfs0(v,u,rt,len+1);
}

int b[N][N],c[N][N],e[N];
vector<int> raw;

int len;
// vector<int> rj[N],ri[N],rk[N];
int cj[N][N],ci[N][N],ck[N][N];
void dfs(int u,int father,int bel,int dep) {
    if(dep==len) {
        // rj[bel].pb(e[u]);
        cj[bel][e[u]]++;
    }
    if(dep>len) {
        // ri[bel].pb(b[u][dep]);
        // rk[bel].pb(c[u][dep]);
        if(b[u][dep]!=-1) ci[bel][b[u][dep]]++;
        if(c[u][dep]!=-1) ck[bel][c[u][dep]]++;
    }
    for(int v:G[u]) if(v!=father) {
        dfs(v,u,bel,dep+1);
    }
}

void solve() {
    cin>>n>>k;
    rep(i,1,n) G[i].clear();
    rep(i,1,n-1) {
        int u,v; cin>>u>>v;
        G[u].pb(v),G[v].pb(u);
    }
    rep(i,1,n) cin>>a[i];

    if(-k>n) {
        cout<<n<<'\n';
        return;
    }
    if(k>0||(-k)%2==1) {
        rep(i,1,n) rep(j,1,n) d[i][j]=-1;
        rep(i,1,n) dfs0(i,0,i,0);
        int ans=n;
        rep(i,1,n) rep(j,i+1,n) if(abs(a[i]-a[j])==d[i][j]+k) ans++;
        cout<<ans<<'\n';
        return;
    }

    raw.clear();
    rep(i,1,n) raw.pb(a[i]);
    sort(all(raw)),unq(raw);

    int sz=raw.size();
    rep(i,1,n) {
        int pos=0;
        per(j,n-1,0) {
            while(pos<sz&&a[i]-k/2-j>raw[pos]) pos++;
            if(pos<sz&&a[i]-k/2-j==raw[pos]) b[i][j]=pos;
            else b[i][j]=-1;
        }
        pos=0;
        rep(j,0,n-1) {
            while(pos<sz&&a[i]+k/2+j>raw[pos]) pos++;
            if(pos<sz&&a[i]+k/2+j==raw[pos]) c[i][j]=pos;
            else c[i][j]=-1;
        }
        e[i]=lower_bound(all(raw),a[i])-raw.begin();
    }
    // rep(i,1,n) {
    //     rep(j,0,n-1) cout<<b[i][j]<<' '; cout<<'\n';
    // }
    // rep(i,1,n) {
    //     rep(j,0,n-1) cout<<c[i][j]<<' '; cout<<'\n';
    // }
    // rep(i,1,n) {
    //     rep(j,0,n-1) cout<<a[i]+j<<' '; cout<<'\n';
    // }
    // rep(i,1,n) cout<<e[i]<<' '; cout<<'\n';
    // rep(i,0,sz-1) cout<<raw[i]<<' '; cout<<'\n';

    int ans=n;
    len=(-k)/2;
    rep(mid,1,n) {
        // rep(i,1,n) rj[i].clear(),ri[i].clear(),rk[i].clear();
        for(int i:G[mid]) {
            rep(j,0,sz-1) ci[i][j]=cj[i][j]=ck[i][j]=0;
        }
        // rep(j,0,sz-1) ci[mid][j]=cj[mid][j]=ck[mid][j]=0;
        // if(k==0) {
        //     cj[mid][e[mid]]++;
        // }

        for(int i:G[mid]) {
            dfs(i,mid,i,1);
        }
        rep(i,0,sz-1) {
            int f[2][2]={{1,0},{0,0}};
            int g[2][2]={{1,0},{0,0}};
            for(int j:G[mid]) {
                int ff[2][2]={},gg[2][2]={};
                rep(u,0,1) rep(v,0,1) {
                    add(ff[u][v],(ll)f[u][v]*(1+cj[j][i])%MOD);
                    if(u) add(ff[u][v],(ll)f[u-1][v]*ci[j][i]%MOD);
                    if(v) add(ff[u][v],(ll)f[u][v-1]*ck[j][i]%MOD);
                    add(gg[u][v],(ll)g[u][v]);
                    if(u) add(gg[u][v],(ll)g[u-1][v]*ci[j][i]%MOD);
                    if(v) add(gg[u][v],(ll)g[u][v-1]*ck[j][i]%MOD);
                }
                swap(f,ff),swap(g,gg);
                // cout<<ci[j][i]<<' '<<cj[j][i]<<' '<<ck[k][i]<<'\n';
            }
            rep(u,0,1) rep(v,0,1) cout<<f[u][v]<<' '; cout<<'\n';
            rep(u,0,1) rep(v,0,1) cout<<g[u][v]<<' '; cout<<'\n';
            int res=0;
            if(k!=0) {
                rep(u,0,1) rep(v,0,1) if(u+v) {
                    add(res,f[u][v]),sub(res,g[u][v]);
                }
            } else {
                if(i==e[mid]) {
                    rep(u,0,1) rep(v,0,1) if(u+v) {
                        add(res,g[u][v]);
                    }
                } else res=0;
            }
            // cout<<' '<<mid<<' '<<i<<' '<<res<<'\n';
            add(ans,res);
        }
        // cout<<mid<<' '<<ans<<'\n'; ans=0;
    }
    rep(i,1,n) rep(j,1,n) d[i][j]=-1;
    rep(i,1,n) dfs0(i,0,i,0);
    rep(i,1,n) rep(j,i+1,n) if(abs(a[i]-a[j])==d[i][j]+k) ans--;
    cout<<ans<<'\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int t; cin>>t; while(t--) solve();
    return 0;
}