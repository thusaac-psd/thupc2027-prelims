#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
typedef long long ll;
struct Point {
    ll x, y;
    Point operator - (const Point &t) const {
        return Point{x - t.x, y - t.y};
    }
    ll mo() { return x * x - y * y; }
} p[3], q[3];
bool check(Point a, Point b, Point c, Point d) {
    Point dba = {b.x - a.x, b.y - a.y};
    Point dcb = {c.x - b.x, c.y - b.y};
    Point a1 = {c.x + dba.x, c.y + dba.y};
    Point a2 = {c.x + dcb.x, c.y + dcb.y};
    Point da1 = {a.x - a1.x, a.y - a1.y};
    Point da2 = {a.x - a2.x, a.y - a2.y};
    ll Am = da1.y * da2.x - da1.x * da2.y;
    ll Az = d.y * da2.x - d.x * da2.y - a.y * da2.x + a.x * da2.y;
    if (abs(Az) % abs(Am)) return 0;
    ll Bm = da2.y * da1.x - da2.x * da1.y;
    ll Bz = d.y * da1.x - d.x * da1.y - a.y * da1.x + a.x * da1.y;
    if (abs(Bz) % abs(Bm)) return 0;
    return 1;
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1;
    cin >> T;
    while (T--) {
        For(i, 0, 2) cin >> p[i].x >> p[i].y;
        For(i, 0, 2) cin >> q[i].x >> q[i].y;
        if (check(p[0], p[1], p[2], q[0]) && check(p[1], p[0], p[2], q[1]) && check(p[2], p[0], p[1], q[2])) {
            Point ab1 = p[0] - p[1], ab2 = q[0] - q[1];
            Point bc1 = p[1] - p[2], bc2 = q[1] - q[2];
            Point ca1 = p[2] - p[0], ca2 = q[2] - q[0];
            ll A[3] = {ab1.mo(), bc1.mo(), ca1.mo()};
            ll B[3] = {ab2.mo(), bc2.mo(), ca2.mo()};
            sort(A, A + 3), sort(B, B + 3);
            bool f = 1;
            For(i, 0, 2) if (abs(A[i]) != abs(B[i])) {
                f = 0;
                break;
            }
            if (f) cout << "Yes\n";
            else cout << "No\n";
        } else cout << "No\n";
    }
    return 0;
}