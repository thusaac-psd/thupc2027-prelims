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
ll a[N], b0[N], b1[N];
vector<ll> e[N];
void dfs(ll x,ll fa){
    ll f0,g0,f1,g1;
    f0 = g0 = f1 = g1 = 0;
    for (auto go:e[x]){
        if (go!=fa){
            dfs(go,x);
            ll v = b0[go];
            if (v>f0) ans -= g0, g0 = f0, f0 = v;
            else if (v>g0) ans -= g0, g0 = v;
            else ans -= v;
            v = b1[go];
            if (v>f1) ans -= g1, g1 = f1, f1 = v;
            else if (v>g1) ans -= g1, g1 = v;
            else ans -= v;
        }
    }
    // printf("%lld : positive : %lld , %lld , negative : %lld %lld\n",x,f1,g1,f0,g0);
    ans -= g0 + g1;
    a[x] = a[x] + g1 - g0;
    f1 -= g1, f0 -= g0;
    b0[x] = g0, b1[x] = g1;

    if (a[x]>0){
        ll us = min(a[x],f0);
        ll s = a[x]-us;
        b0[x] += s, ans += s;
        f0 -= us;
        b0[x] += min(f0,f1), b1[x] += min(f0,f1);
    }
    else{
        ll us = min(-a[x],f1);
        ll s = -a[x] - us;
        b1[x] += s, ans += s;
        f1 -= us;
        b0[x] += min(f0,f1), b1[x] += min(f0,f1);
    }
    // printf("b[%lld] = %lld\n",x,b[x]);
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