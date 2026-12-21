#include<bits/stdc++.h>
using namespace std;
#define rd(i,n) for(int i=0;i<n;i++)
#define rp(i,n) for(int i=1;i<=n;i++)
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=b;i>=a;i--)
#define vt vector
#define pb push_back
typedef long long ll;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef unsigned long long ull;
const int N=2000005;
ll n,a[N],x,y;
ll mx[N],mt[N];
vt<int>G[N];
inline void update(int x,ll y){
    if(y>mx[x]){
        mt[x]=mx[x];
        mx[x]=y;
    }else if(y>mt[x]){
        mt[x]=y;
    }
}
inline void dfs(int x,int p){
    mx[x]=mt[x]=0;
//    rep(i,0,n)f[x][i]=0;
    for(auto y:G[x])if(y!=p){
        dfs(y,x);
        ll D1=max(a[y],0ll)-max(a[x],0ll);
        ll D2=max(-a[y],0ll)-max(-a[x],0ll);
        if(D1<D2){
            update(x,mx[y]+D2);
            update(x,mt[y]+D1);
        }else{
            update(x,mx[y]+D1);
            update(x,mt[y]+D2);
        }

        // rep(i,0,n)g[y][i]=1e18;
        // rep(i,0,n)rep(j,0,n){
        //     g[y][i]=min(g[y][i],f[y][j]+max(0ll,j-i+D1)+max(0ll,j-i+D2));
        // }
        // rep(i,0,n)f[x][i]+=g[y][i];
    }
//    cout<<mx[x]<<' '<<mt[x]<<endl;
    // rep(i,0,n)cout<<f[x][i]<<' ';
    // cout<<endl;
}
inline void solve(){
    cin>>n;
    rp(i,n)cin>>a[i];
    rp(i,n)G[i].clear();
    rp(i,n-1){
        cin>>x>>y;
        G[x].pb(y);
        G[y].pb(x);
    }
    dfs(1,0);
    ll ans=abs(a[1])+mx[1]+mt[1];
    // rep(i,0,n)ans=min(ans,abs(a[1])+2*i+f[1][i]);
    cout<<ans<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int t;
    cin>>t;
    rd(_,t)solve();
    return 0;
}