#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    long long x, y;
    
    bool operator==(const Point& o) const {
        return x == o.x && y == o.y;
    }
    
    bool operator<(const Point& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
};

void solve() {
    Point p[3], q[3];
    for (int i = 0; i < 3; ++i) cin >> p[i].x >> p[i].y;
    for (int i = 0; i < 3; ++i) cin >> q[i].x >> q[i].y;

    vector<Point> d(3), e(3);
    for (int i = 0; i < 3; ++i) {
        d[i] = {p[(i + 1) % 3].x - p[i].x, p[(i + 1) % 3].y - p[i].y};
        e[i] = {q[(i + 1) % 3].x - q[i].x, q[(i + 1) % 3].y - q[i].y};
    }

    vector<Point> d_sorted = d;
    vector<Point> e_sorted = e;
    sort(d_sorted.begin(), d_sorted.end());
    sort(e_sorted.begin(), e_sorted.end());
    for (int i = 0; i < 3; ++i) {
        if (!(d_sorted[i] == e_sorted[i])) {
            cout << "No\n";
            return;
        }
    }

    long long Ax = d[0].x, Ay = d[0].y;
    long long Bx = d[1].x, By = d[1].y;
    long long Tx = q[0].x - p[0].x, Ty = q[0].y - p[0].y;
    long long D = Ax * By - Ay * Bx;
    long long Dx = Tx * By - Ty * Bx;
    long long Dy = Ax * Ty - Ay * Tx;
    if (D == 0 || Dx % D != 0 || Dy % D != 0) {
        cout << "No\n";
        return;
    }
    long long x = Dx / D;
    long long y = Dy / D;
    if ((x + y) % 3 == 0) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}