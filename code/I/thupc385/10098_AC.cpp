#include <bits/stdc++.h>
#define int long long
using namespace std;

using i128 = __int128_t;
using pii = pair<i128, i128>;

int T;
i128 ex1, ey1, ex2, ey2;
bool b;
pii solve(i128 u, i128 v) {
    i128 D0 = ex1 * ey2 - ex2 * ey1;
    i128 D1 = u * ey2 - v * ex2;
    i128 D2 = v * ex1 - u * ey1;

    if (D1 % D0 || D2 % D0)
        b = true;

    return {D1 / D0, D2 / D0};
}

bool check(pii a, pii b) {
    i128 x = a.first - b.first;
    i128 y = a.second - b.second;

    return ((x == 1 || x == -1) && y == 0)
        || (x == 0 && (y == 1 || y == -1))
        || (x == 1 && y == -1)
        || (x == -1 && y == 1);
}

signed main() {
    int x1, x2, x3, y1, y2, y3;
    int u1, u2, u3, v1, v2, v3;

    scanf("%lld", &T);

    while (T--) {
        b = false;

        scanf("%lld%lld%lld%lld%lld%lld"
              "%lld%lld%lld%lld%lld%lld",
              &x1, &y1, &x2, &y2, &x3, &y3,
              &u1, &v1, &u2, &v2, &u3, &v3);

        ex1 = x2 - x1;
        ey1 = y2 - y1;
        ex2 = x3 - x1;
        ey2 = y3 - y1;

        pii q1 = solve(u1 - x1, v1 - y1);
        pii q2 = solve(u2 - x1, v2 - y1);
        pii q3 = solve(u3 - x1, v3 - y1);

        if (b) {
            printf("No\n");
            continue;
        }

        if (!check(q1, q2) ||
            !check(q2, q3) ||
            !check(q3, q1)) {
            printf("No\n");
            continue;
        }

        if ((q1.first - q1.second) % 3 == 0 &&
            (q2.first - q2.second - 1) % 3 == 0 &&
            (q3.first - q3.second + 1) % 3 == 0) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }

    return 0;
}