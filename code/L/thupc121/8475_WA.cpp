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
int n,k,a[N],d[N][N],st[N];
ll ans,inv[N];
vector<int>e[N];
unordered_map<int,int>c1[N],c2[N];
unordered_map<int,ll>mul;
ll qp(ll a,int b){ll ans=1;for(;b;b>>=1,a=a*a%mod)if(b&1)ans=ans*a%mod;return ans;}
void dfs0(int x,int p,int*d) {
    d[x]=d[p]+1;
    for(int y:e[x])if(y!=p)dfs0(y,x,d);
}
void dfs1(int x,int p,int d) {
    st[++st[0]]=x;
    if(st[0]>k)c1[st[st[0]-k]][a[x]-(d-k)]++;
    if(st[0]>=k&&k)c2[st[st[0]-k+1]][a[x]-(d-k)]++;
    for(int y:e[x])if(y!=p)dfs1(y,x,d+1);
    st[0]--;
}
void dfs2(int x,int p,int d) {
    if(k) {
        for(int y:e[x])if(y!=p) {
            for(auto[i,j]:c2[y]) {
                if(mul.count(i))ans=(ans+j*(mul[i]-(!d)))%mod,mul[i]=mul[i]*(j+1)%mod;
                else if(d==0)mul[i]=j+1;
                // gdb(x,y,i,j,ans);
            }
        }
    }else {
        for(auto[i,j]:c1[x]) {
            if(mul.count(i))ans=(ans+j*mul[i])%mod,mul[i]=mul[i]*(j+1)%mod;
            else if(d==0)mul[i]=j+1;
            // gdb(x,i,j,ans);
        }
    }
    for(int y:e[x])if(y!=p) {
        for(auto[i,j]:c2[y])mul[i]=mul[i]*inv[j+1]%mod;
        if(d==0)for(auto&t:mul)t.se--;
        dfs2(y,x,d+1);
        if(d==0)for(auto&t:mul)t.se++;
        for(auto[i,j]:c2[y])mul[i]=mul[i]*(j+1)%mod;
    }
    if(k) {
        for(int y:e[x])if(y!=p) {
            for(auto[i,j]:c2[y])
                if(mul.count(i))mul[i]=mul[i]*inv[j+1]%mod;
        }
    }else {
        for(auto[i,j]:c1[x])
            if(mul.count(i))mul[i]=mul[i]*inv[j+1]%mod;
    }
}
void solve() {
    cin>>n>>k;
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=1,x,y;i<n;i++)cin>>x>>y,e[x].emplace_back(y),e[y].emplace_back(x);
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)dfs0(i,0,d[i]);
    if(k%2||k>0) {
        ll ans=n;
        for(int i=1;i<=n;i++)for(int j=1;j<i;j++)
            if(abs(a[i]-a[j])==d[i][j]-1+k)ans++;
        cout<<ans<<'\n';
        return;
    }
    k=-k/2;
    for(int i=1;i<=n;i++) {
        for(int j=1;j<=n;j++)c1[j].clear(),c2[j].clear();
        dfs1(i,0,0),mul.clear(),dfs2(i,0,0);
        // gdb(i,ans);
    }
    cout<<(ans+n)%mod<<'\n';
}
int main() {
    #ifndef ONLINE_JUDGE
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
    #endif
    ios::sync_with_stdio(0),cin.tie(0);
    for(int i=1;i<N;i++)inv[i]=qp(i,mod-2);
    int tt;cin>>tt;
    while(tt--)solve();
    return 0;
}