#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pi=pair<int,int>;
#define fi first
#define se second
template<typename T>void debug(char *s,T x){cerr<<s<<" = "<<x<<'\n';}
template<typename T,typename ...Ar>void debug(char*s,T x,Ar...y) {
    int dep=0;
    while(*s!=','||dep)dep+=(*s=='('?1:*s==')'?-1:0),cerr<<*s++;
    cerr<<" = "<<x<<", ",debug(s+1,y...);
}
#define gdb(...) debug((char*)#__VA_ARGS__,__VA_ARGS__)
const int N=2e3+5,mod=1e9+7;
int n,k,m,a[N],d[N][N],st[N],b[N];
ll ans,inv[N],mul[N];
vector<int>e[N],c2[N];
vector<pi>c[N];
struct FastMod {
  long long m;
  int p;
  void init(int pp) {
    m = ((__int128)1 << 64) / pp;
    p = pp;
  }
  auto operator()(long long x) -> int { return x - ((__int128(x) * m) >> 64) * p; }
} md;
ll qp(ll a,int b){ll ans=1;for(;b;b>>=1,a=a*a%mod)if(b&1)ans=ans*a%mod;return ans;}
void dfs0(int x,int p,int*d) {
    d[x]=d[p]+1;
    for(int y:e[x])if(y!=p)dfs0(y,x,d);
}
void dfs1(int x,int p,int d) {
    st[++st[0]]=x;
    if(st[0]>k&&!k)c2[st[st[0]-k]].emplace_back(a[x]-(d-k));
    if(st[0]>=k&&k)c2[st[st[0]-k+1]].emplace_back(a[x]-(d-k));
    for(int y:e[x])if(y!=p)dfs1(y,x,d+1);
    st[0]--;
}
void dfs2(int x,int p,int d) {
    if(k) {
        for(int y:e[x])if(y!=p) {
            for(auto[i,j]:c[y]) {
                if(~mul[i])ans=md(ans+j*mul[i]),mul[i]=md((mul[i]+(!d))*(j+1)-(!d));
                else if(d==0)mul[i]=j;
            }
        }
    }else {
        for(auto[i,j]:c[x]) {
            if(~mul[i])ans=md(ans+j*mul[i]),mul[i]=md(mul[i]*(j+1));
            else if(d==0)mul[i]=j;
        }
    }
    for(int y:e[x])if(y!=p) {
        if(k){
        if(d){for(auto[i,j]:c[y])if(~mul[i])mul[i]=md(mul[i]*inv[j+1]);else mul[i]=0;}
        else for(auto[i,j]:c[y])if(~mul[i])mul[i]=md((mul[i]+1)*inv[j+1]-1);
        }
        dfs2(y,x,d+1);
        if(k){
        if(d){for(auto[i,j]:c[y])if(~mul[i])mul[i]=md(mul[i]*(j+1));else mul[i]=0;}
        else for(auto[i,j]:c[y])if(~mul[i])mul[i]=md((mul[i]+1)*(j+1)-1);
        }
    }
    if(k) {
        for(int y:e[x])if(y!=p) {
            for(auto[i,j]:c[y])
                if(~mul[i])mul[i]=md(mul[i]*inv[j+1]);
        }
    }else {
        for(auto[i,j]:c[x])
            if(~mul[i])mul[i]=md(mul[i]*inv[j+1]);
    }
}
void solve() {
    cin>>n>>k,ans=0;
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=1,x,y;i<n;i++)cin>>x>>y,e[x].emplace_back(y),e[y].emplace_back(x);
    for(int i=1;i<=n;i++)cin>>a[i];
    if(k%2||k>0||abs(k)>n) {
        for(int i=1;i<=n;i++)dfs0(i,0,d[i]);
        ll ans=n;
        for(int i=1;i<=n;i++)for(int j=1;j<i;j++)
            if(abs(a[i]-a[j])==d[i][j]-1+k)ans++;
        cout<<ans<<'\n';
        return;
    }
    k=-k/2;
    for(int i=1;i<=n;i++) {
        for(int j=1;j<=n;j++)c2[j].clear();
        dfs1(i,0,0),m=0;
        for(int j=1;j<=n;j++)for(auto x:c2[j])b[++m]=x;
        sort(b+1,b+m+1),m=unique(b+1,b+m+1)-b-1;
        vector<int>ct(m+1),ok(m+1);
        if(k) {
            for(int j:e[i])for(auto&t:c2[j])ok[lower_bound(b+1,b+m+1,t)-b]=1;
        }else {
            for(auto&t:c2[i])ok[lower_bound(b+1,b+m+1,t)-b]=1;
        }
        for(int j=1;j<=n;j++) {
            c[j].clear();
            for(auto&t:c2[j])ct[t=lower_bound(b+1,b+m+1,t)-b]++;
            for(auto t:c2[j])if(ct[t]&&ok[t]) {
                c[j].emplace_back(t,ct[t]);
                ct[t]=0;
            }
        }
        fill(mul,mul+m+1,-1);
        dfs2(i,0,0);
    }
    cout<<(ans+n)%mod<<'\n';
}
int main() {
    #ifndef ONLINE_JUDGE
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
    #endif
    ios::sync_with_stdio(0),cin.tie(0);
    md.init(mod);
    for(int i=1;i<N;i++)inv[i]=qp(i,mod-2);
    int tt;cin>>tt;
    while(tt--)solve();
    return 0;
}