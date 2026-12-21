#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
struct Point {
    ll x, y;
    Point operator + (const Point &rhs) const {
        return Point{x + rhs.x, y + rhs.y};
    }
};
struct Tri {
    Point a, b, c;
} ori, chg, tar;
bool same(Tri t1, Tri t2) {
    ll dtx = t1.a.x - t2.a.x;
    ll dty = t1.a.y - t2.a.y;
    if (t1.b.x - t2.b.x != dtx) return 0;
    if (t1.c.x - t2.c.x != dtx) return 0;
    if (t1.b.y - t2.b.y != dty) return 0;
    if (t1.c.y - t2.c.y != dty) return 0;
    return 1;
}
bool check(Point a, Point b) {
    if (a.x == 0 && a.y == 0) return 1;
    if (b.x == 0 || b.y == 0) return 0;
    if (a.x % b.x != 0) return 0;
    ll k = a.x / b.x;
    return b.y * k == a.y;
}
inline void solve() {
    cin >> ori.a.x >> ori.a.y >> ori.b.x >> ori.b.y >> ori.c.x >> ori.c.y;
    cin >> tar.a.x >> tar.a.y >> tar.b.x >> tar.b.y >> tar.c.x >> tar.c.y;
    chg = ori;
    chg.a.x = chg.b.x + chg.c.x - chg.a.x;
    chg.a.y = chg.b.y + chg.c.y - chg.a.y;
    Tri ori1 = ori;
    Point oridt2 = Point{ori.b.x - ori.a.x, ori.b.y - ori.a.y};
    Tri ori2 = Tri{ori.b + oridt2, ori.c + oridt2, ori.a + oridt2};
    Point oridt3 = Point{ori.a.x - ori.b.x, ori.a.y - ori.b.y};
    Tri ori3 = Tri{ori.c + oridt3, ori.a + oridt3, ori.b + oridt3};

    Tri chg1 = chg;
    Point chgdt2 = Point{chg.b.x - chg.a.x, chg.b.y - chg.a.y};
    Tri chg2 = Tri{chg.b + chgdt2, chg.c + chgdt2, chg.a + chgdt2};
    Point chgdt3 = Point{chg.a.x - chg.b.x, chg.a.y - chg.b.y};
    Tri chg3 = Tri{chg.c + chgdt3, chg.a + chgdt3, chg.b + chgdt3};

    Point newb = Point{chg.a.x - ori.a.x, chg.a.y - ori.a.y};
    // cout << ori.a.x - tar.a.x << " " << ori.a.y - tar.a.y << "\n";
    // cout << newb.x << " " << newb.y << "\n";
    if (same(ori1, tar)) {
        // cout << "[1]";
        if (check(Point{ori1.a.x - tar.a.x, ori1.a.y - tar.a.y}, newb)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
        // if ((ori1.a.x - tar.a.x) * newb.y == (ori1.a.y - tar.a.y) * newb.x) {
        //     cout << "Yes\n";
        // } else {
        //     cout << "No\n";
        // }
    } else if (same(ori2, tar)) {
        // cout << "[2]";
        if (check(Point{ori2.a.x - tar.a.x, ori2.a.y - tar.a.y}, newb)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
        // if ((ori2.a.x - tar.a.x) * newb.y == (ori2.a.y - tar.a.y) * newb.x) {
        //     cout << "Yes\n";
        // } else {
        //     cout << "No\n";
        // }
    } else if (same(ori3, tar)) {
        // cout << "[3]";
        if (check(Point{ori3.a.x - tar.a.x, ori3.a.y - tar.a.y}, newb)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
        // if ((ori3.a.x - tar.a.x) * newb.y == (ori3.a.y - tar.a.y) * newb.x) {
        //     cout << "Yes\n";
        // } else {
        //     cout << "No\n";
        // }
    } else if (same(chg1, tar)) {
        // cout << "[4]";
        if (check(Point{chg1.a.x - tar.a.x, chg1.a.y - tar.a.y}, newb)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
        // if ((chg1.a.x - tar.a.x) * newb.y == (chg1.a.y - tar.a.y) * newb.x) {
        //     cout << "Yes\n";
        // } else {
        //     cout << "No\n";
        // }
    } else if (same(chg2, tar)) {
        // cout << "[5]";
        if (check(Point{chg2.a.x - tar.a.x, chg2.a.y - tar.a.y}, newb)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
        // if ((chg2.a.x - tar.a.x) * newb.y == (chg2.a.y - tar.a.y) * newb.x) {
        //     cout << "Yes\n";
        // } else {
        //     cout << "No\n";
        // }
    } else if (same(chg3, tar)) {
        // cout << "[6]";
        if (check(Point{chg3.a.x - tar.a.x, chg3.a.y - tar.a.y}, newb)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
        // if ((chg3.a.x - tar.a.x) * newb.y == (chg3.a.y - tar.a.y) * newb.x) {
        //     cout << "Yes\n";
        // } else {
        //     cout << "No\n";
        // }
    } else {
        cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}