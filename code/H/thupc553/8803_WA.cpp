#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <vector>
#include <cstring>
#ifdef _WIN32
#define getchar _getchar_nolock
#define putchar _putchar_nolock
#else
#define getchar getchar_unlocked
#define putchar putchar_unlocked
#endif
#define pll pair<ll,ll>
#define pld pair<ld,ld>
typedef long long ll;
typedef long double ld;
typedef __int128 i128;
namespace io {
    using namespace std;
    template <typename T> void debug (T x) {
        cerr<<x<<'\n';
    }
    template <typename T> void debuglen (T x) {
        cerr<<x<<' ';
    }
    template <typename T,typename...Args> void debug (T x,Args...args) {
        debuglen(x);
        debug(args...);
    }
    template <typename T> void debug (T*lt,T*rt) {
        ll len=rt-lt;
        for (ll i=0;i<len;i++) {
            debuglen(*(lt+i));
        }
        cerr<<'\n';
    }
    inline ll read () {
        char x=getchar();
        ll ans=0,f=1;
        while (x<'0'||x>'9') {
            if (x=='-') {
                f=-1;
            }
            x=getchar();
        }
        while (x>='0'&&x<='9') {
            ans=(ans<<1)+(ans<<3);
            ans+=(x^'0');
            x=getchar();
        }
        return ans*f;
    }
    template <typename T> void write (T x) {
        if (x<0) {
            putchar('-');
            x=-x;
        }
        if (x>=10) {
            write(x/10);
        }
        putchar(x%10+'0');
    }
    template <typename T> inline void print (T x) {
        write(x);
        putchar('\n');
    }
    template <typename T> inline void printlen (T x) {
        write(x);
        putchar(' ');
    }
    template <typename T,typename...Args> inline void print (T x,Args...args) {
        printlen(x);
        print(args...);
    }
    template <typename T> inline void print (T*lt,T*rt) {
        ll len=rt-lt;
        for (ll i=0;i<len;i++) {
            if (i==len-1) {
                print(*(lt+i));
                return;
            }
            printlen(*(lt+i));
        }
    }
}
using namespace io;
const ll N=2e6+5,mod=1e9+7,inf=2e18;
const ld eps=1e-6;
ll n,a[N];
vector<ll> v[N];
inline void solve () {
    n=read();
    ll ans=0;
    for (ll i=1;i<=n;i++) {
        a[i]=read();
        ans+=abs(a[i]);
    }
    for (ll i=1;i<n;i++) {
        ll ul=read(),vl=read();
        v[ul].push_back(vl);
        v[vl].push_back(ul);
        if (a[ul]<0&&a[vl]<0) {
            ans+=max(a[ul],a[vl]);
        }
        if (a[ul]>0&&a[vl]>0) {
            ans-=min(a[ul],a[vl]);
        }
    }
    for (ll i=1;i<=n;i++) {
        if (v[i].size()<=2) {
            continue;
        }
        vector<ll> kl;
        for (auto it : v[i]) {
            if (a[it]>0) {
                kl.push_back(a[it]);
            }
        }
        sort(kl.begin(),kl.end(),greater<ll>());
        for (ll j=2;j<kl.size();j++) {
            ll val=kl[j];
            if (val>max(0ll,a[i])) {
                ans-=(val-max(0ll,a[i]));
            }
        }
        kl.clear();
        for (auto it : v[i]) {
            if (a[it]<0) {
                kl.push_back(-a[it]);
            }
        }
        sort(kl.begin(),kl.end(),greater<ll>());
        for (ll j=2;j<kl.size();j++) {
            ll val=kl[j];
            if (val>max(0ll,-a[i])) {
                ans-=(val-max(0ll,-a[i]));
            }
        }
    }
    print(ans);
    for (ll i=1;i<=n;i++) {
        v[i].clear();
    }
}
int main () {
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    ll T=read();
    while (T--) {
        solve();
    }
    return 0;
}