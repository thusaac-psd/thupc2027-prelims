#include <vector>
#include <iostream>
#include <algorithm>


using namespace std;
using ll = long long;
using ld = long double;

struct Point {
    ll x;
    ll y;

    Point operator+(Point other) {
        return { x + other.x, y + other.y };
    }

    Point operator-(Point other) {
        return { x - other.x, y - other.y };
    }

    Point operator*(ll d) {
        return { x * d, y * d };
    }

    long long dist() {
        return x * x + y * y;
    }

    ll det(Point other) {
        return (x * other.y - y * other.x);
    }

    void output() {
        cout << x << ' ' << y << endl;
    }
};

Point p1, p2, p3;
Point q1, q2, q3;

bool check() {
    vector<ll> a;
    a.push_back((p1 - p2).dist());
    a.push_back((p3 - p2).dist());
    a.push_back((p1 - p3).dist());
    vector<ll> b;
    b.push_back((q1 - q2).dist());
    b.push_back((q3 - q2).dist());
    b.push_back((q1 - q3).dist());

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    for (int i = 0; i < 3; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

// b 是 a 的整数倍
bool check(Point a, Point b) {
    if (a.x == 0) {
        if (b.y / a.y * a.y == b.y) return true;
        return false;
    }
    if (a.y == 0) {
        if (b.x / a.x * a.x == b.x) return true;
        return false;
    }

    if (b.y / a.y * a.y != b.y) return false;
    if (b.x / a.x * a.x != b.x) return false;
    return true;
}


bool check(Point a, Point b, Point t) {
    // cout << "checking :" << endl;
    // a.output(); b.output(); t.output();

    if (a.det(t) == 0) {
        if (check(a, t)) return true;
        return false;
    }
    if (b.det(t) == 0) {
        if (check(b, t)) return true;
        return false;
    }

    ll v1 = t.x * b.y - t.y * b.x;
    ll v2 = t.x * a.y - t.y * a.x;
    ll c1 = a.x * b.y - a.y * b.x;
    ll c2 = b.x * a.y - b.y * a.x;

    if (v1 != 0 && c1 == 0) return false;
    if (v2 != 0 && c2 == 0) return false;
    if (c1 != 0) {
        if (v1 / c1 * c1 != v1) return false;
    }
    if (c2 != 0) {
        if (v2 / c2 * c2 != v2) return false;
    }
    return true;
}

bool check_p1() {
    return (check((p2 - p3) * 3, (p3 + p2 - p1 - p1), q1 - p1)
        || check((p2 - p3) * 3, (p3 + p2 - p1 - p1), q1 - (p2 + p2 - p3)));
}

bool check_p3() {
    return (check((p1 - p2) * 3, (p1 + p2 - p3 - p3), q3 - p3)
        || check((p1 - p2) * 3, (p1 + p2 - p3 - p3), q3 - (p2 + p2 - p1)));
}

bool check_p2() {
    return (check((p1 - p3) * 3, (p3 + p1 - p2 - p2), q2 - p2)
        || check((p1 - p3) * 3, (p3 + p1 - p2 - p2), q2 - (p1 + p1 - p3)));
}



void solve() {
    cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
    cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;

    if (!check()) {
        cout << "NO" << endl;
        // cout << "!!!" << endl;
        return;
    }
    if (check_p1() && check_p2() && check_p3()) {
        cout << "YES" << endl;
        return;
    }
    cout << "NO" << endl;

}


int main() {
    std::ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve();
    }
    return 0;
}


