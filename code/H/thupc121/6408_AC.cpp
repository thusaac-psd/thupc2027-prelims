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
const int N=4e6+5;
int n,n0,a[N];
ll ans,f[N],g[N];
vector<int>e[N];
void dfs(int x,int p) {
    f[x]=g[x]=0;
    for(int y:e[x])if(y!=p) {
        dfs(y,x);
        ll tf=f[y]+max(0,a[x]-a[y]),tg=g[y]+max(0,a[y]-a[x]);
        ans=max(ans,max(f[x]+tg,g[x]+tf));
        f[x]=max(f[x],tf),g[x]=max(g[x],tg);
    }
    ans=max(ans,max(f[x],g[x]));
}
void solve() {
    cin>>n,n0=n,ans=0;
    for(int i=1;i<=n;i++)cin>>a[i],e[i].clear();
    for(int i=1,x,y;i<n;i++)cin>>x>>y,e[x].emplace_back(y),e[y].emplace_back(x);
    for(int i=1;i<=n;i++)if(a[i]&&e[i].size()<=1) {
        a[++n0]=0,e[n0]={i};
        e[i].emplace_back(n0);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int tt;cin>>tt;
    while(tt--)solve();
    return 0;
}