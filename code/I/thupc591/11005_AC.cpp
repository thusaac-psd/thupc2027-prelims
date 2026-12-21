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
int dir[6][4] = {{1, 0, 0, 1}, {-1, 1, 0, 1}, {-1, 1, -1, 0}, {0, -1, -1, 0}, {0, -1, 1, -1}, {1, 0, 1, -1}};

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
        if (((u[i].fi-u[i].se)%3+3)%3 != 0) {
            cout << "No\n";
            return ;
        }
    }
    for (int i = 0; i < 6; i++) {
        pair<int,int> B,C;
        B.fi = b[1].fi+dir[i][0]*x.fi+dir[i][1]*y.fi;
        B.se = b[1].se+dir[i][0]*x.se+dir[i][1]*y.se;
        C.fi = b[1].fi+dir[i][2]*x.fi+dir[i][3]*y.fi;
        C.se = b[1].se+dir[i][2]*x.se+dir[i][3]*y.se;
        if (B == b[2] && C == b[3]) {
            cout << "Yes\n";
            return ;
        }
    }
    cout << "No\n";
}

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}