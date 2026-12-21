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
mt19937 rnd(time(0));
void solve() {
    // n=rnd()%100+2;
    in(n);
    int k=(n+1)/2;
    cout<<k<<endl;
    rep(i,1,k) cout<<i<<' '<<i+k-1<<endl;
    // int t=n;
    // string s="";
    // rep(i,1,k) {
    //     int f=(i<=t&&i+k-1>=t);
    //     s+=(f+'0');
    // }
    string s;
    cin>>s;
    // cout<<t<<"fff\n";
    if(s[0]=='1') {
        int st=0;
        rep(j,0,k-1) {
            if(s[j]!='1') break;
            st++;
        }
        cout<<st<<endl;
        // if(t!=st) exit(0);
    }else {
        int st=n+(n%2);
        rep1(j,k-1,0) {
            if(s[j]!='1') break;
            st--;
        }
        cout<<st<<endl;
        // if(t!=st) exit(0);
    }
}
signed main() {
    while(T--) {
        solve();
    }
    return false;
}