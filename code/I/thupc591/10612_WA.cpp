#include <iostream>
#include <algorithm>
#include <cstdio>
#include <set>
#include <vector>
using namespace std;
#define int long long
#define N 200005
#define fi first
#define se second

pair<int,int> a[5], b[5];
pair<int,int> u[5];

void solve() {
    for (int i = 1; i <= 3; i++) cin >> a[i].fi >> a[i].se;
    for (int i = 1; i <= 3; i++) cin >> b[i].fi >> b[i].se;
    pair<int,int> x,y;
    x = {a[2].fi-a[1].fi, a[2].se-a[1].se};
    y = {a[3].fi-a[1].fi, a[3].se-a[1].se};
    for (int i = 1; i <= 3; i++) {
        if ((y.fi*(b[i].se-a[i].se)-y.se*(b[i].fi-a[i].fi)) % (x.se*y.fi-x.fi*y.se)) {
            cout << "No\n";
            return ;
        }
        if ((x.fi*(b[i].se-a[i].se)-x.se*(b[i].fi-a[i].fi)) % (x.fi*y.se-x.se*y.fi)) {
            cout << "No\n";
            return ;
        }
        u[i].fi = (y.fi*(b[i].se-a[i].se)-y.se*(b[i].fi-a[i].fi))/(x.se*y.fi-x.fi*y.se);
        u[i].se = (x.fi*(b[i].se-a[i].se)-x.se*(b[i].fi-a[i].fi))/(x.fi*y.se-x.se*y.fi);
        // u[i].fi = ((b[i].fi-a[i].fi)*y.se - (b[i].se-a[i].se)*y.fi)/(x.fi-x.se);
        // u[i].se = ((b[i].fi-a[i].fi)*x.se - (b[i].se-a[i].se)*x.fi)/(y.fi-y.se);
        // cout << ((b[i].fi-a[i].fi)*y.se - (b[i].se-a[i].se)*y.fi)  << ' ' << (x.fi-x.se) << '\n';
        if (((u[i].fi-u[i].se)%3+3)%3 != 0) {
            cout << "No\n";
            return ;
        }
    }
    for (int i = 1; i <= 3; i++)
        for (int j = i+1; j <= 3; j++) {
            if ((a[i].fi-a[j].fi)*(a[i].fi-a[j].fi) + (a[i].se-a[j].se)*(a[i].se-a[j].se) != (b[i].fi-b[j].fi)*(b[i].fi-b[j].fi) + (b[i].se-b[j].se)*(b[i].se-b[j].se)) {
                cout << "No\n";
                return ;
            }
        }
    cout << "Yes\n";
}

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}