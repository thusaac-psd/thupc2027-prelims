#include <bits/stdc++.h>
#define rep(i, x, y) for (int i = (x); i <= (y); ++i)
#define drep(i, x, y) for (int i = (x); i >= (y); --i)
#define pb push_back
#define pii pair<int, int>
#define fi first
#define se second
#define ALL(A) (A).begin(), (A).end()
#define fastio ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ep emplace_back
using namespace std;
using i64 = long long; using u64 = unsigned long long; using db = double; using lb = double;
template<typename T> inline void cmin(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> inline void cmax(T &x, const T &y) { x = x > y ? x : y; }
const int N = 2e5 + 5;
using i128 = __int128;
struct pt {
    i128 x, y;
    pt() { x = y = 0; }
    pt(i128 a, i128 b) { x = a, y = b; }
};
pt operator *(pt x, i64 y) { return pt(x.x * y, x.y * y); }
pt operator -(pt x, pt y) { return pt(x.x - y.x, x.y - y.y); }
pt operator +(pt x, pt y) { return pt(x.x + y.x, x.y + y.y); }
bool operator ==(pt x, pt y) { return x.x == y.x && x.y == y.y; }
inline i128 det(pt x, pt y) { return x.x * y.y - x.y * y.x; }
inline pt rd() {
    i64 x, y; cin >> x >> y;
    return pt(x, y);
}
pt p1, p2, p3, q1, q2, q3;
inline i128 gcd(i128 x, i128 y) { return y ? gcd(y, x % y) : x; }
inline bool check(pt a, pt b, pt t) {
    i128 d = det(a, b);
    if(d) return det(t, b) % d == 0 && det(a, t) % d == 0;
    if(det(a, t) || det(b, t)) return 0;
    if(a.x || b.x) return t.x % gcd(a.x, b.x) == 0;
    if(a.y || b.y) return t.y % gcd(a.y, b.y) == 0;
    return t.x == 0 && t.y == 0;
}
inline void solve() {
    p1 = rd(), p2 = rd(), p3 = rd();
    q1 = rd(), q2 = rd(), q3 = rd();
    p1 = p1 - p3, p2 = p2 - p3;
    q1 = q1 - q3, q2 = q2 - q3;
    if(check(p2 - p1 * 2, p1 - p2 * 2, q3 - p3)) {
        rep(i, 0, 5) {
            if(p1 == q1 && p2 == q2) return cout << "Yes\n", void();
            if(i & 1) p2 = p1 - p2; else p1 = p2 - p1;
        }
    }
    cout << "No\n";
}
int main() {
    fastio; int T; cin >> T;
    while(T--) solve(); return 0;
}