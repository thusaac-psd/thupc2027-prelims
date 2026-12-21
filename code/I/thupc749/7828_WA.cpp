#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T;
    cin >> T;

    while (T--) {
        ll x[3], y[3], u[3], v[3];

        for (int i = 0; i < 3; i++) cin >> x[i] >> y[i];
        for (int i = 0; i < 3; i++) cin >> u[i] >> v[i];

        bool f = 1;
        ll t, tt;

        ll a[3][2], b[3][2];
        a[0][0] = x[0] - x[1];
        a[0][1] = y[0] - y[1];
        a[1][0] = x[1] - x[2];
        a[1][1] = y[1] - y[2];
        a[2][0] = x[2] - x[0];
        a[2][1] = y[2] - y[0];

        b[0][0] = u[0] - u[1];
        b[0][1] = v[0] - v[1];
        b[1][0] = u[1] - u[2];
        b[1][1] = v[1] - v[2];
        b[2][0] = u[2] - u[0];
        b[2][1] = v[2] - v[0];

        if (a[0][0] > a[1][0] || (a[0][0] == a[1][0] && a[0][1] > a[1][1])) {
            t = a[0][0];
            tt = a[0][1];
            a[0][0] = a[1][0];
            a[0][1] = a[1][1];
            a[1][0] = t;
            a[1][1] = tt;
        }

        if (a[0][0] > a[2][0] || (a[0][0] == a[2][0] && a[0][1] > a[2][1])) {
            t = a[0][0];
            tt = a[0][1];
            a[0][0] = a[2][0];
            a[0][1] = a[2][1];
            a[2][0] = t;
            a[2][1] = tt;
        }

        if (a[1][0] > a[2][0] || (a[1][0] == a[2][0] && a[1][1] > a[2][1])) {
            t = a[1][0];
            tt = a[1][1];
            a[1][0] = a[2][0];
            a[1][1] = a[2][1];
            a[2][0] = t;
            a[2][1] = tt;
        }

        if (b[0][0] > b[1][0] || (b[0][0] == b[1][0] && b[0][1] > b[1][1])) {
            t = b[0][0];
            tt = b[0][1];
            b[0][0] = b[1][0];
            b[0][1] = b[1][1];
            b[1][0] = t;
            b[1][1] = tt;
        }

        if (b[0][0] > b[2][0] || (b[0][0] == b[2][0] && b[0][1] > b[2][1])) {
            t = b[0][0];
            tt = b[0][1];
            b[0][0] = b[2][0];
            b[0][1] = b[2][1];
            b[2][0] = t;
            b[2][1] = tt;
        }

        if (b[1][0] > b[2][0] || (b[1][0] == b[2][0] && b[1][1] > b[2][1])) {
            t = b[1][0];
            tt = b[1][1];
            b[1][0] = b[2][0];
            b[1][1] = b[2][1];
            b[2][0] = t;
            b[2][1] = tt;
        }

        for (int i = 0; i < 3; i++) {
            if (a[i][0] != b[i][0] || a[i][1] != b[i][1]) {
                f = 0;
                break;
            } 
        }
        if (!f) {
            cout << "No" << "\n";
            continue;
        }

        int pr[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};

        bool ff = 0;
        for (int k = 0; k < 6; k++) {
            ll dx = u[pr[k][0]] - x[0];
            ll dy = v[pr[k][0]] - y[0];

            bool f_ = 1;
            for (int i = 1; i < 3; i++) {
                if (u[pr[k][i]] - x[i] != dx || v[pr[k][i]] - y[i] != dy) {
                    f_ = 0;
                    break;
                }
            }

            if (f_ && dx % 2 == 0 && dy % 2 == 0) {
                ff = 1;
                break;
            }

            ll sx = x[0] + u[pr[k][0]];
            ll sy = y[0] + v[pr[k][0]];

            bool ff_ = 1;
            for (int i = 1; i < 3; i++) {
                if (x[i] + u[pr[k][i]] != sx || y[i] + v[pr[k][i]] != sy) {
                    ff_ = 0;
                    break;
                }
            }

            if (ff_) {
                for (int i = 0; i < 3; i++) {
                    ll mx = x[i] + x[(i + 1) % 3];
                    ll my = y[i] + y[(i + 1) % 3];

                    if ((sx - mx) % 2 == 0 && (sy - my) % 2 == 0) ff = 1;
                }
                if (ff) break;
            }
        }
        if (ff) cout << "Yes" << "\n";
        else cout << "No" << "\n";
    }
    return 0;
}