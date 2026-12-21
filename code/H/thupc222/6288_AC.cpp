#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
#define pb push_back
#define rep(i,x,y) for(register int i=x;i<=y;i++)
#define rep1(i,x,y) for(register int i=x;i>=y;--i)
#define int long long
#define il inline
template<class T> il void in(T &x) {
    x = 0; char ch = getchar();
    int f = 1;
    while (ch < '0' || ch > '9') {if(ch=='-') f = -1; ch = getchar(); }
    while (ch >= '0' && ch <= '9') { x = (x << 3) + (x << 1) + (ch ^ 48); ch = getchar(); }
    x *= f;
}
int T=1;
const int N=2e6+10;
vector<int>v[N];
int pl[N],dl[N];
int n,a[N],res;
int p1[N],p2[N];
void dfs(int x,int fa) {
    p1[x]=p2[x]=0;
    for(auto to:v[x]) {
        if(to==fa) continue;
        dfs(to,x);
        int dlt1=max(0ll,a[x])-max(0ll,a[to]),dlt2=max(0ll,-a[x])-max(0ll,-a[to]);
        int now1=max(0ll,p1[to]-min(dlt1,dlt2)),now2=max(0ll,p2[to]-max(dlt1,dlt2));
        if(p1[x]<=now1) {
            p2[x]=p1[x];
            p1[x]=now1;
        }else if(p2[x]<now1) p2[x]=now1;
        if(p1[x]<=now2) {
            p2[x]=p1[x];
            p1[x]=now2;
        }else if(p2[x]<now2) p2[x]=now2;
    }
}
void solve() {
    in(n);
    rep(i,1,n) in(a[i]),v[i].clear(),pl[i]=dl[i]=false;
    res=0;
    rep(i,1,n-1) {
        int x,y;
        in(x),in(y);
        v[x].pb(y);
        v[y].pb(x);
    }
    dfs(1,0);
    res=abs(a[1])+p1[1]+p2[1];
    printf("%lld\n",res);
}
signed main() {
    // freopen("s.out","w",stdout);
    in(T);
    while(T--) {
        solve();
    }
    return false;
}