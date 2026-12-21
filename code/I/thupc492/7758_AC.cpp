#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
using ll = long long;

struct Point {
    ll x, y;
};
i128 cross(const Point& a, const Point& b) {
    return (i128)a.x * b.y - (i128)a.y * b.x;
}
bool divisible(i128 a, i128 b) {
    if (b < 0) b = -b;
    return a % b == 0;
}
struct State {
    i128 r1x, r1y;
    i128 r2x, r2y;
    i128 r3x, r3y;
    ll dx, dy;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<State> states = {
        {-1, -1,  2, -1, -1,  2,  0,  0},
        { 1,  1,  1, -2, -2,  1,  1,  1},
        { 1, -2, -2,  1,  1,  1, -2,  1},
        {-2,  1,  1,  1,  1, -2,  1, -2},
        { 2, -1, -1,  2, -1, -1,  0,  3},
        {-1,  2, -1, -1,  2, -1,  3,  0}
    };
    int T;
    cin >> T;
    while (T--) {
        Point p[3], q[3];
        for (int i = 0; i < 3; i++) {
            cin >> p[i].x >> p[i].y;
        }
        for (int i = 0; i < 3; i++) {
            cin >> q[i].x >> q[i].y;
        }
        Point a{p[1].x - p[0].x, p[1].y - p[0].y};
        Point b{p[2].x - p[0].x, p[2].y - p[0].y};
        i128 area = cross(a, b);
        i128 absArea = area < 0 ? -area : area;
        bool ok = true;
        i128 Qx[3], Qy[3];
        for (int i = 0; i < 3; i++) {
            Point w{q[i].x - p[0].x, q[i].y - p[0].y};
            i128 numX = cross(w, b);
            i128 numY = cross(a, w);
            if (!divisible(numX, area) || !divisible(numY, area)) {
                ok = false;
                break;
            }
            Qx[i] = numX / area;
            Qy[i] = numY / area;
        }
        if (!ok) {
            cout << "No\n";
            continue;
        }
        i128 Sx = Qx[0] + Qx[1] + Qx[2];
        i128 Sy = Qy[0] + Qy[1] + Qy[2];
        i128 r1x = 3 * Qx[0] - Sx;
        i128 r1y = 3 * Qy[0] - Sy;
        i128 r2x = 3 * Qx[1] - Sx;
        i128 r2y = 3 * Qy[1] - Sy;
        i128 r3x = 3 * Qx[2] - Sx;
        i128 r3y = 3 * Qy[2] - Sy;
        int match = -1;
        for (int k = 0; k < (int)states.size(); k++) {
            if (r1x == states[k].r1x && r1y == states[k].r1y &&
                r2x == states[k].r2x && r2y == states[k].r2y &&
                r3x == states[k].r3x && r3y == states[k].r3y) {
                match = k;
                break;
            }
        }
        if (match == -1) {
            cout << "No\n";
            continue;
        }
        i128 dx = Sx - 1 - states[match].dx;
        i128 dy = Sy - 1 - states[match].dy;
        if (dx % 3 == 0 && dy % 3 == 0 && (dx - dy) % 9 == 0) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    return 0;
}