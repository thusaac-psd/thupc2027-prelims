#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define inf INT_MAX
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w=1; n=0; char ch=getchar();
    while (!isdigit(ch) && ch!=EOF){ if (ch=='-') w=-1; ch=getchar(); }
    while (isdigit(ch) && ch!=EOF){ n=(n<<3)+(n<<1)+(ch&15); ch=getchar(); }
    n*=w;
}
template<typename T>inline void write(T x){
    if (x==0){ putchar('0'); return ; }
    T tmp;
    if (x>0) tmp=x;
    else tmp=-x;
    if (x<0) putchar('-');
    char F[105];
    long long cnt=0;
    while (tmp){
        F[++cnt]=tmp%10+48;
        tmp/=10;
    }
    while (cnt) putchar(F[cnt--]);
}
#define Min(x,y) x = min(x,y)
#define Max(x,y) x = max(x,y)
//基础配置=================================================================================
const ll N = 2000005;
ll n,m,ans;
ll a[N];
ll f[N], g[N];
vector<ll> e[N];
ll calc(ll x,ll y){
    if (x==0) return abs(y);
    if (y==0) return 0;
    if (x>0){
        if (y<0) return abs(y);
        if (y>0) return max(0ll,y-x);
        assert(0);
    }
    else{
        if (y>0) return abs(y);
        if (y<0) return max(0ll,x-y);
        assert(0);
    }
    assert(0);
}
void dfs(ll x,ll fa){
    f[x] = g[x] = 0;
    ll fv1 = calc(0,a[x]), fv2 = 0, ft1 = x;
    ll gv1 = 0, gv2 = 0, gt1 = x;
    for (auto go:e[x]){
        if (go!=fa){
            dfs(go,x);
            ll v = f[go] + calc(a[go],a[x]);
            if (v>fv1) fv2 = fv1, fv1 = v, ft1 = go;
            else Max(fv2,v);
            v = g[go] + calc(a[x],a[go]);
            if (v>gv1) gv2 = gv1, gv1 = v, gt1 = go;
            else Max(gv2,v);
        }
    }
    if (ft1!=gt1) Max(ans,fv1+gv1);
    else Max(ans,fv2+gv1), Max(ans,fv1+gv2);
    f[x] = fv1, g[x] = gv1;
}
void work(){
    ll i,j;
    read(n);
    fr(i,0,n+1) e[i].clear();
    fr(i,1,n) read(a[i]);
    fr(i,2,n){
        ll x,y;
        read(x), read(y);
        e[x].push_back(y), e[y].push_back(x);
    }
    ans = 0, dfs(1,-1);
    printf("%lld\n",ans);
}
int main(){
	// freopen("a.in","r",stdin);
//	freopen(".out","w",stdout);
    ll qt; read(qt);
    while (qt--) work();
    return 0;
}
//g++ a.cpp -o a -Wall -Wl,--stack=512000000 -std=c++11 -O2