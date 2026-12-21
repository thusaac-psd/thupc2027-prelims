#include <bits/stdc++.h>
using namespace std;

#define int long long

int x[3], y[3], u[3], v[3];

bool chk() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < i; ++j) {
            if (x[i] - x[j] != u[i] - u[j]) return false;
            if (y[i] - y[j] != v[i] - v[j]) return false;
        }
    }
    return true;
}

void op(int i) {
    x[i] = x[0] + x[1] + x[2] - 2 * x[i];
    y[i] = y[0] + y[1] + y[2] - 2 * y[i];
}

bool check() {
    if (!chk()) return false;

    using i128 = __int128_t;

    i128 ax = (i128)x[1] + x[2] - 2 * (i128)x[0];
    i128 ay = (i128)y[1] + y[2] - 2 * (i128)y[0];

    i128 bx = (i128)x[0] + x[2] - 2 * (i128)x[1];
    i128 by = (i128)y[0] + y[2] - 2 * (i128)y[1];

    i128 tx = (i128)u[0] - x[0];
    i128 ty = (i128)v[0] - y[0];

    i128 D = ax * by - bx * ay;

    i128 m = tx * by - bx * ty;
    i128 n = ax * ty - tx * ay;

    return m % D == 0 && n % D == 0;
}

void solve() {
    for (int i = 0; i < 3; ++i)
        cin >> x[i] >> y[i];

    for (int i = 0; i < 3; ++i)
        cin >> u[i] >> v[i];

    op(0);
    if (check()) {
        puts("Yes");
        return;
    }
    op(0);

    op(1);
    if (check()) {
        puts("Yes");
        return;
    }
    op(1);

    op(2);
    if (check()) {
        puts("Yes");
        return;
    }
    op(2);

    op(0);

    op(0);
    if (check()) {
        puts("Yes");
        return;
    }
    op(0);

    op(1);
    if (check()) {
        puts("Yes");
        return;
    }
    op(1);

    op(2);
    if (check()) {
        puts("Yes");
        return;
    }
    op(2);

    puts("No");
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) solve();

    return 0;
}