#include <bits/stdc++.h>
#define int long long
using namespace std;
struct Z {
    bool b;
    int s, t;
};
void solve() {
    int x1, x2, x3, y1, y2, y3, u1, u2, u3, v1, v2, v3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    int xA = x2 - x1, yA = y2 - y1;
    int xB = x3 - x1, yB = y3 - y1;
    auto check = [&](int x1, int y1, int x2, int y2, int x3, int y3) {
        return (x2 - x1 == xA && y2 - y1 == yA && x3 - x1 == xB && y3 - y1 == yB) ||
               (x1 - x2 == xA && y1 - y2 == yA && x1 - x3 == xB && y1 - y3 == yB);
    };
    if (!(
        check(u1, v1, u2, v2, u3, v3) ||
        check(u1, v1, u3, v3, u2, v2) ||
        check(u2, v2, u1, v1, u3, v3) ||
        check(u2, v2, u3, v3, u1, v1) ||
        check(u3, v3, u1, v1, u2, v2) ||
        check(u3, v3, u2, v2, u1, v1)
    )) {
        cout << "No\n";
        return;
    }
    auto calc = [&](int x, int y, int u, int v) -> Z {
        int p = (u - x) * yA - (v - y) * xA;
        int q = yA * xB - yB * xA;
        if (!q) {
            return {0, 0, 0};
        }
        int t = p / q;
        bool b = 1;
        if (t * q != p) {
            b = 0;
        }
        int s = (xA ? (u - x - t * xB) / xA : (v - y - t * yB) / yA);
        if (xA * s != u - x - t * xB) {
            b = 0;
        }
        return {b, s, t};
    };
    auto r1 = calc(x1, y1, u1, v1);
    auto r2 = calc(x2, y2, u2, v2);
    auto r3 = calc(x3, y3, u3, v3);
    if (!r1.b || !r2.b || !r3.b) {
        cout << "No\n";
        return;
    }
    if ((r1.s - r1.t) % 3 || (r2.s - r2.t) % 3 || (r3.s - r3.t) % 3) {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}