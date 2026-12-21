#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
// using ld = long double;
using ld = __int128_t;

constexpr int MAXN = 2e5 + 5;
// constexpr ll MOD = 1e9 + 7;
// constexpr ll MOD = 998244353;
// constexpr ld EPS = 1e-12;
// constexpr double PI = acos(-1.0);

int sgn(ld x) {
    if (x < 0) return -1;
    if (x > 0) return 1;
    return 0;
}

bool eq(ld x, ld y) {
    return sgn(x - y) == 0;
}

struct pt {
    ld x, y;
    pt(ld _x = 0, ld _y = 0) : x(_x), y(_y) {}
    ld norm() const { return x * x + y * y; }
    // ld abs() const { return sqrt(x * x + y * y); }
    // ld arg() const { return atan2(y, x); }
};

pt operator+ (const pt &a, const pt &b) { return {a.x + b.x, a.y + b.y}; }
pt operator- (const pt &a, const pt &b) { return {a.x - b.x, a.y - b.y}; }
pt operator* (const pt &a, ld k) { return {a.x * k, a.y * k}; }
pt operator* (ld k, const pt &a) { return {a.x * k, a.y * k}; }
pt operator/ (const pt &a, ld k) { return {a.x / k, a.y / k}; }
bool operator== (const pt &a, const pt &b) { return eq(a.x, b.x) && eq(a.y, b.y); }
bool operator< (const pt &a, const pt &b) { return eq(a.x, b.x) ? a.y < b.y : a.x < b.x; }

ld dot(const pt &a, const pt &b) { return a.x * b.x + a.y * b.y; }
ld cross(const pt &a, const pt &b) { return a.x * b.y - a.y * b.x; }
ld cross(const pt &a, const pt &b, const pt &c) { return cross(b - a, c - a); }
pt rot90(const pt &a) { return {-a.y, a.x}; }
// pt rot(const pt &a, ld ang) { return {a.x * cos(ang) - a.y * sin(ang), a.x * sin(ang) + a.y * cos(ang)}; }

void solve() {
    pt p[3], q[3];
    for (int i = 0; i < 3; i++) {
        ll x, y;
        cin >> x >> y;
        p[i] = pt(x, y);
    }
    for (int i = 0; i < 3; i++) {
        ll x, y;
        cin >> x >> y;
        q[i] = pt(x, y);
    }
    ld det = cross(p[1] - p[0], p[2] - p[0]);
    pt r[3];
    for (int i = 0; i < 3; i++) {
        ld da = cross(q[i] - p[0], p[2] - p[0]);
        ld db = cross(p[1] - p[0], q[i] - p[0]);
        if ((da % det != 0) || (db % det != 0)) {
            cout << "No\n";
            return;
        }
        r[i] = pt(da / det, db / det);
    }
    for (int i = 0; i < 3; i++) {
        int j = ((r[i].x - r[i].y) % 3 + 3) % 3;
        if (i != j) {
            cout << "No\n";
            return;
        }
    }
    ld mx = min({r[0].x, r[1].x, r[2].x});
    ld my = min({r[0].y, r[1].y, r[2].y});
    vector<pt> arr;
    for (int i = 0; i < 3; i++) {
        arr.push_back(r[i] - pt(mx, my));
    }
    sort(arr.begin(), arr.end());
    if ((arr[0] == pt(0, 0)) && (arr[1] == pt(0, 1)) && (arr[2] == pt(1, 0))) {
        cout << "Yes\n";
    } else if ((arr[0] == pt(0, 1)) && (arr[1] == pt(1, 0)) && (arr[2] == pt(1, 1))) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    // T = 1;
    while (T--) solve();
}
