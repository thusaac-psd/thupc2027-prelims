#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve() {
    int xa, ya, xb, yb, xc, yc;
    cin >> xa >> ya >> xb >> yb >> xc >> yc;
    int ua, va, ub, vb, uc, vc;
    cin >> ua >> va >> ub >> vb >> uc >> vc;

    int ux = xa - xc, uy = ya - yc;
    int vx = xb - xc, vy = yb - yc;
    int uxs = ua - uc, uys = va - vc;
    int vxs = ub - uc, vys = vb - vc;

    bool ok = 0;
    if(ux == uxs && uy == uys && vx == vxs && vy == vys) ok = 1;
    if(-ux + vx == uxs && -uy + vy == uys && vx == vxs && vy == vys) ok = 1;
    if(ux == uxs && uy == uys && ux - vx == vxs && uy - vy == vys) ok = 1;
    if(-vx == uxs && -vy == uys && -ux == vxs && -uy == vys) ok = 1;
    if(-vx == uxs && -vy == uys && ux - vx == vxs && uy - vy == vys) ok = 1;
    if(-ux + vx == uxs && -uy + vy == uys && -ux == vxs && -uy == vys) ok = 1;

    if(!ok) {
        cout << "No\n";
        return ;
    }

    int wx = uc - xc, wy = vc - yc;
    int cuv = ux * vy - uy * vx;
    int cwv = wx * vy - wy * vx;
    int cuw = ux * wy - uy * wx;
    int d = abs(cuv);

    if(d == 0) {
        cout << "No\n";
        return ;
    }

    bool flag = ((cwv % d + d) % d == 0 && ((cuw % d + d) % d) % d == 0);

    if(flag) {
        int m = cwv / cuv;
        int n = cuw / cuv;
        if((m % 3 + 3) % 3 == (n % 3 + 3) % 3) cout << "Yes\n";
        else cout << "No\n";
    }
    else cout << "No\n";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while(T--) solve();
    return 0;
}
