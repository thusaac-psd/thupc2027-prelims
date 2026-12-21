#include <iostream>

using namespace std;
typedef long long ll;

int t;

struct Point {
    ll x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

Point operator+(const Point& a, const Point& b) { return Point{a.x + b.x, a.y + b.y}; }
Point operator-(const Point& a, const Point& b) { return Point{a.x - b.x, a.y - b.y}; }
Point neg(const Point& a) { return Point{-a.x, -a.y}; }

bool sameDifferences(Point d1, Point d2, Point e1, Point e2) {
    Point s = neg(d1 + d2);
    Point states[6][2] = {
        {d1, d2},
        {s, d2},
        {d2, d1},
        {d1, s},
        {s, d1},
        {d2, s},
    };
    for (int i = 0; i < 6; ++i) {
        if (states[i][0] == e1 && states[i][1] == e2) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin >> t;
    while (t--) {
        Point p[3], q[3];
        for (int i = 0; i < 3; ++i) cin >> p[i].x >> p[i].y;
        for (int i = 0; i < 3; ++i) cin >> q[i].x >> q[i].y;
        Point d1 = p[1] - p[0], d2 = p[2] - p[1];
        Point e1 = q[1] - q[0], e2 = q[2] - q[1];
        bool flag = sameDifferences(d1, d2, e1, e2);
        if (flag) {
            Point shift = q[0] - p[0];
            ll det = d1.x * d2.y - d1.y * d2.x;
            ll an = shift.x * d2.y - shift.y * d2.x;
            ll bn = d1.x * shift.y - d1.y * shift.x;
            if (an % det != 0 || bn % det != 0) {
                flag = false;
            } else {
                ll a = an / det, b = bn / det;
                if ((a % 3 + b % 3) % 3 != 0) flag = false;
            }
        }
        cout << (flag ? "Yes\n" : "No\n");
    }
    return 0;
}
