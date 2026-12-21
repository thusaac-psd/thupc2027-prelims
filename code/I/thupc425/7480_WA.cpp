// Time: 2026-12-13 13:14:32

#include <bits/stdc++.h>
#define int long long
using namespace std;

int T;
struct Point {
    int x, y;
    Point operator-(const Point &other) {
        Point res;
        res.x = x - other.x;
        res.y = y - other.y;
        return res;
    }
};
Point p1, p2, p3, q1, q2, q3;

int cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

int val(Point v) {
    int tmp = round(v.x) - round(v.y);
    return (tmp % 3 + 3) % 3;
}
bool check(Point v1, Point v2) {
    bool flag1 = abs(v1.x - v2.x) <= 1;
    bool flag2 = abs(v1.y - v2.y) <= 1;
    return flag1 && flag2;
}

string solve() {
    Point v2 = p2 - p1, v3 = p3 - p1;
    int det = cross(v2, v3);

    Point q[3] = {q1, q2, q3}, v[3];
    for (int i = 0; i < 3; i++) {
        Point tmp = q[i] - p1;
        int numx = cross(tmp, v3), numy = cross(v2, tmp);
        if (numx % det != 0 || numy % det != 0) return "No";
        v[i].x = numx / det, v[i].y = numy / det;
    }
    if (val(v[0]) != 0 || val(v[1]) != 1 || val(v[2]) != 2) return "No";
    if (!check(v[0], v[1]) || !check(v[1], v[2]) || !check(v[0], v[2])) return "No";
    return "Yes";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    //	freopen("file.in","r",stdin);
    //	freopen("file.out","w",stdout);

    cin >> T;
    while (T--) {
        cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
        cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
        cout << solve() << "\n";
    }

    return 0;
}