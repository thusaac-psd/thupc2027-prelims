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
int T,n;ll a[200005];
ll b[65][65],c[65][65],val[65][65];
vector<int> v[65][65];
pair<ll,pii> getval(ll x)
{
    int a = 0, b = 0;
    while(x % 2 == 0) x /= 2, a++;
    while(x % 3 == 0) x /= 3, b++;
    return mpr(x, mpr(a, b));
}
void solve()
{
    rep(i,0,60) rep(j,0,60) b[i][j] = c[i][j] = 0, v[i][j].clear();
    ll sum = 0;
    scanf("%d",&n);
    rep(i,1,n) scanf("%lld",a+i);
    rep(i,1,n) sum += a[i];
    int n2 = 0, n3 = 0;
    auto res = getval(sum);
    n2 = res.se.fi, n3 = res.se.se;
    rep(i,1,n) {
        auto u = getval(a[i]);
        if(u.fi != res.fi || u.se.fi > n2 || u.se.se > n3) {
            puts("NO");
            return;
        }
        b[u.se.fi][u.se.se]++;
        v[u.se.fi][u.se.se].pb(i);
    }
    val[0][0] = 1;
    rep(i,1,n2) val[i][0] = val[i - 1][0] * 2;
    rep(i,0,n2) rep(j,1,n3) val[i][j] = val[i][j - 1] * 3;
    vector<pair<pii,int>> op;
    c[n2][n3] = 1;
    //printf("%lld %d %d\n",sum,n2,n3);
    per(i,n2,0) {
        ll s = 0;
        rep(j,0,n3) {
            while(b[i][j] > 0) {
                int p = j;
                while(p <= n3 && c[i][p] == 0) p++;
                if(p == n3 + 1) {
                    puts("NO");
                    return;
                }
                per(k,p-1,j) op.pb(mpr(mpr(i,k),3));
                c[i][p]--;
                rep(k,j,p-1) c[i][k] += 2;
                b[i][j]--;
            }
        }
        if(i > 0) rep(j,0,n3) {
            c[i - 1][j] = c[i][j] * 2;
            rep(k,1,c[i][j]) op.pb(mpr(mpr(i-1,j),2));
            c[i][j] = 0;
        }
    }
    reverse(op.begin(),op.end());
    puts("YES");
    //for(auto [w,num] : op) printf("%d %d %d\n",w.fi,w.se,num);
    printf("%d\n",(int)op.size());
    for(auto [w,num] : op) {
        vector<int> o;
        assert(v[w.fi][w.se].size() >= num);
        rap(i,0,num) o.pb(v[w.fi][w.se].back()),v[w.fi][w.se].pop_back();
        int id = inf;
        for(int x : o) id = min(id, x);
        printf("%d ",num);
        rap(i,0,num) printf("%d%c",o[i],i+1==num?'\n':' ');
        if(num == 2) {
            v[w.fi+1][w.se].pb(id);
        }
        else {
            v[w.fi][w.se+1].pb(id);
        }
    }
}
int main()
{
    scanf("%d",&T);
    while(T--) solve();
    return 0;
}