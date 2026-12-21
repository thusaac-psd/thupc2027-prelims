#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;

    Point operator - (const Point& o) const {
        return {x - o.x, y - o.y};
    }

    bool operator < (const Point& o) const {
        return x == o.x ? y < o.y : x < o.x;
    }

    bool operator == (const Point& o) const {
        return x == o.x && y == o.y;
    }
};

Point a[3], b[3];
Point p[3], q[3];

long long cross(Point u, Point v) {
    return u.x * v.y - v.x * u.y;
}

void work() {
    for (int i = 0; i < 3; ++i) cin >> a[i].x >> a[i].y;
    for (int i = 0; i < 3; ++i) cin >> b[i].x >> b[i].y;

    for (int i = 0; i < 3; ++i) p[i] = a[i] - a[(i + 1) % 3], q[i] = b[i] - b[(i + 1) % 3];
    sort(p, p + 3), sort(q, q + 3);
    for (int i = 0; i < 3; ++i) if (!(p[i] == q[i])) {cout << "No\n"; return;}

    Point x = a[1] - a[0], y = a[2] - a[0], z = b[0] - a[0];
    long long s = cross(x, y), d1 = cross(z, x), d2 = cross(y, z);
    if (d1 % s != 0 || d2 % s != 0) cout << "No\n";
    else cout << ((d1 / s % 3 + 3) % 3 == (d2 / s % 3 + 3) % 3 ? "Yes\n" : "No\n");
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T; cin >> T; while (T--) work();
    return 0;
}