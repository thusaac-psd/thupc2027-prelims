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
int n;
void solve() {
    in(n);
    int k=(n+1)/2;
    cout<<k<<endl;
    rep(i,1,k) cout<<i<<' '<<i+k-1<<endl;
    string s;
    cin>>s;
    if(s[0]=='1') {
        int st=0;
        rep(j,0,k-1) {
            if(s[j]!='1') break;
            st++;
        }
        cout<<st<<endl;
    }else {
        int st=0;
        rep1(j,k-1,0) {
            if(s[j]!='1') break;
            st++;
        }
        cout<<st<<endl;
    }
}
signed main() {
    while(T--) {
        solve();
    }
    return false;
}