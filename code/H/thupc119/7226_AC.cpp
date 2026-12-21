#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mit map<int,int>::iterator
#define sit set<int>::iterator
#define itrm(g,x) for(mit g=x.begin();g!=x.end();g++)
#define itrs(g,x) for(sit g=x.begin();g!=x.end();g++)
#define ltype int
#define rep(i,j,k) for(ltype(i)=(j);(i)<=(k);(i)++)
#define rap(i,j,k) for(ltype(i)=(j);(i)<(k);(i)++)
#define per(i,j,k) for(ltype(i)=(j);(i)>=(k);(i)--)
#define pii pair<int,int>
#define fi first
#define se second
#define mpr make_pair
#define pb push_back
#define fastio ios::sync_with_stdio(false)
#define check(x) if(x>=mod) x-=mod
const int inf=0x3f3f3f3f,mod=1000000007;
const double pi=3.1415926535897932,eps=1e-6;
template <typename T> void chmax(T &x,T y){if(x < y) x = y;}
template <typename T> void chmin(T &x,T y){if(x > y) x = y;}
int qpow(int x,int y){
    int ret = 1;
    while(y) {
        if(y & 1) ret = (ll)ret * x % mod;
        x = (ll)x * x % mod;
        y >>= 1;
    }
    return ret;
}
int n,a[2000005];
vector<int> v[2000005];
ll dfs(int x,int fa,ll &ans)
{
    ll mx1 = (ll)abs(a[x]), mx2 = 0;
    for(int to : v[x]) {
        if(to == fa) continue;
        ll d = dfs(to, x, ans) + abs(a[x] - a[to]);
        if(d > mx1) mx2 = mx1, mx1 = d;
        else if(d > mx2) mx2 = d;
    }
    ans = max(ans, mx1 + mx2);
    return mx1;
}
void solve()
{
    rep(i,0,n) v[i].clear();
    scanf("%d",&n);
    rep(i,1,n) scanf("%d",a+i);
    rap(i,1,n) {
        int x,y;
        scanf("%d%d",&x,&y);
        v[x].pb(y);v[y].pb(x);
    }
    ll ans = 0;
    dfs(1, 0, ans);
    rep(i,1,n) ans = max(ans, (ll)abs(a[i]) * 2);
    printf("%lld\n",ans/2);
}
int main()
{
    int T;
    scanf("%d",&T);
    while(T--) solve();
    return 0;
}