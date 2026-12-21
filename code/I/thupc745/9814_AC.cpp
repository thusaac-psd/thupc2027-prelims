#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Point {
    ll x, y;
    Point operator-(const Point& o) const {
        return {x - o.x, y - o.y};
    }
    bool operator<(const Point& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
    bool operator==(const Point& o) const {
        return x == o.x && y == o.y;
    }
};
ll cross(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}
bool solve() {
    Point p1, p2, p3;
    Point q1, q2, q3;
    cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
    cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
    array<Point, 3> ep = {p2 - p3, p3 - p1, p1 - p2};
    array<Point, 3> eq = {q2 - q3, q3 - q1, q1 - q2};
    sort(ep.begin(), ep.end());
    sort(eq.begin(), eq.end());
    if (ep != eq) {
        return false;
    }
    Point e1 = p2 - p1;
    Point e2 = p3 - p1;
    Point d = q1 - p1;
    ll D = cross(e1, e2);
    ll na = cross(d, e2);
    ll nb = cross(e1, d);
    if (na % D != 0 || nb % D != 0) {
        return false;
    }
    ll a = na / D;
    ll b = nb / D;
    return (a % 3 - b % 3) % 3 == 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        cout << (solve() ? "Yes" : "No")<<endl;
    }
    return 0;
}