#include<bits/stdc++.h>
#define int long long
#define mod 998244353ll
using namespace std;

int T;
struct point {
    int x, y;
    point operator-(const point& t)const {
        return { x - t.x,y - t.y };
    }
    point operator+(const point& t)const {
        return { x + t.x,y + t.y };
    }
    bool operator==(const point& t)const {
        return x == t.x && y == t.y;
    }
}p[4], q[4], u, v;

bool check(point w) {
    int t1 = w.x * u.y - w.y * u.x, t2 = v.x * u.y - u.x * v.y;
    if (t1 < 0) t1 = -t1;
    if (t2 < 0) t2 = -t2;
    if (t2 != 0 && t1 % t2 != 0) return 0;
    t1 = w.x * v.y - w.y * v.x, t2 = u.x * v.y - v.x * u.y;
    if (t1 < 0) t1 = -t1;
    if (t2 < 0) t2 = -t2;
    if (t2 != 0 && t1 % t2 != 0) return 0;
    return 1;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> T;
    while (T--) {
        for (int i = 1; i <= 3; i++) cin >> p[i].x >> p[i].y;
        for (int i = 1; i <= 3; i++) cin >> q[i].x >> q[i].y;
        u = (p[3] - p[1]) + (p[3] - p[2]);
        v = (p[2] - p[1]) + (p[2] - p[3]);
        if (!check(q[1] - p[1]) || !check(q[2] - p[2]) || !check(q[3] - p[3])) {
            cout << "No\n";
            continue;
        }
        if ((q[2] - q[1]) == (p[3] - p[2])) {
            if ((q[3] - q[2]) == (p[2] - p[1])) {
                cout << "Yes\n";
                continue;
            }
            if ((q[3] - q[2]) == (p[1] - p[3])) {
                cout << "Yes\n";
                continue;
            }
        }
        if ((q[2] - q[1]) == (p[1] - p[3])) {
            if ((q[3] - q[2]) == (p[3] - p[2])) {
                cout << "Yes\n";
                continue;
            }
            if ((q[3] - q[2]) == (p[2] - p[1])) {
                cout << "Yes\n";
                continue;
            }
        }
        if ((q[2] - q[1]) == (p[2] - p[1])) {
            if ((q[3] - q[2]) == (p[1] - p[3])) {
                cout << "Yes\n";
                continue;
            }
            if ((q[3] - q[2]) == (p[3] - p[2])) {
                cout << "Yes\n";
                continue;
            }
        }
        cout << "No\n";
    }

    return 0;
}
