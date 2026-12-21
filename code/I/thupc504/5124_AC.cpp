#include <array>
#include <cstdio>
using namespace std;

using i64 = long long;
using P = array<i64, 2>;

P add(P x, P y) {
    return {x[0] + y[0], x[1] + y[1]};
}

P neg(P x) {
    return {-x[0], -x[1]};
}

P sub(P x, P y) {
    return add(x, neg(y));
}

auto cross(P a, P b) {
    return a[0] * b[1] - a[1] * b[0];
}

int main() {
    int T;
    scanf("%d", &T);
    for (int _ = 0; _ < T; ++_) {
        P p1, p2, p3, q1, q2, q3;
        for (P *p : {&p1, &p2, &p3, &q1, &q2, &q3}) {
            for (auto &v : *p) {
                scanf("%lld", &v);
            }
        }

        P u = sub(p2, p1), v = sub(p3, p1);
        P a = sub(q2, q1), b = sub(q3, q1);
        P z = sub(q1, p1);

        auto m = cross(u, v);
        auto x = cross(z, v);
        auto y = cross(u, z);
        if (x % m != 0 || y % m != 0 || (x - y) % (3 * m) != 0) {
            puts("no");
            continue;
        }

        P comb_a[] = {u, sub(v, u), sub(v, u), neg(v), neg(v), u};
        P comb_b[] = {v, v, neg(u), neg(u), sub(u, v), sub(u, v)};
        bool f = false;
        for (int i = 0; i < 6; ++i) {
            f |= (a == comb_a[i] && b == comb_b[i]);
        }

        if (!f) {
            puts("No");
        } else {
            puts("yes");
        }
    }
    return 0;
}

