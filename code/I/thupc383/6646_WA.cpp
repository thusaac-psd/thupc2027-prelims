#include <bits/stdc++.h>
using namespace std;
int gcd(int x, int y) { return y ? gcd(y, x % y) : x; }
void solve() {
    int px[10], py[10], qx[10], qy[10];
    for (int i = 1; i <= 3; i++) cin >> px[i] >> py[i];
    for (int i = 1; i <= 3; i++) cin >> qx[i] >> qy[i];

    int px_g = 0, py_g = 0, qx_g = 0, qy_g = 0;
    for (int i = 1; i <= 3; i++) {
        px_g = gcd(px_g, px[i]);
        qx_g = gcd(qx_g, qx[i]);
        py_g = gcd(py_g, py[i]);
        qy_g = gcd(qy_g, qy[i]);
    }
    if (qx_g % px_g || qy_g % py_g) {
        cout << "No\n";
        return;
    }

    for (int i = 1; i <= 3; i++) {
        if ((px[i] - qx[i]) != (py[i] - qy[i])) {
            cout << "No\n";
            return;
        }
    }
    cout << "Yes\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}