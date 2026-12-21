#include <bits/extc++.h>
using namespace std;

template <typename T>
using lim = numeric_limits<T>;
template <typename T>
using prq = priority_queue<T>;
template <typename T>
using urq = priority_queue<T, vector<T>, greater<T>>;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
ostream &operator<<(ostream &os, i128 x) {
    if (x == lim<i128>::min()) return os << "-170141183460469231731687303715884105728";
    if (x < lim<i64>::max() && x > lim<i64>::min()) return os << i64(x);
    if (x < 0) os << '-', x = -x;
    static int stk[100];
    int top = 0;
    while (x != 0) stk[top++] = x % 10, x /= 10;
    while (top--) os << stk[top];
    return os;
}
ostream &operator<<(ostream &os, u128 x) {
    if (x < lim<u64>::max()) return os << u64(x);
    static int stk[100];
    int top = 0;
    while (x != 0) stk[top++] = x % 10, x /= 10;
    while (top--) os << stk[top];
    return os;
}
#define For(i, a, b) for (int i = (a); i <= (b); i++)
#define Rof(i, a, b) for (int i = (a); i >= (b); i--)
#define Fo(i, a) for (auto i : a)
#define pb push_back
#define ob pop_back
#define fi first
#define se second
#define m0(p) memset(p, 0, sizeof(p))
#define mmx(p) memset(p, 0x3f, sizeof(p))
#define mmn(p) memset(p, 0xcf, sizeof(p))
#define sr cin
#define sw cout
#define endl '\n'

#define int i64
#define double long double

pair<double, double> calc(int u, int v, int a, int b, int c, int d) {
    return {(1.0 * v * b - 1.0 * u * d) / (1.0 * b * c - 1.0 * a * d),
            (1.0 * u * c - 1.0 * v * a) / (1.0 * b * c - 1.0 * a * d)};
}

int dis(pair<int, int> a, pair<int, int> b) { return max(abs(a.fi - b.fi), abs(a.se - b.se)); }

signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T;
    sr >> T;
    while (T--) {
        int x1, y1, x2, y2, x3, y3;
        int u1, v1, u2, v2, u3, v3;
        sr >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        sr >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
        x2 -= x1;
        y2 -= y1;
        x3 -= x1;
        y3 -= y1;
        u1 -= x1;
        v1 -= y1;
        u2 -= x1;
        v2 -= y1;
        u3 -= x1;
        v3 -= y1;
        auto t1 = calc(u1, v1, x2, y2, x3, y3);
        auto t2 = calc(u2, v2, x2, y2, x3, y3);
        auto t3 = calc(u3, v3, x2, y2, x3, y3);
        // sw << t1.fi << " " << t1.se << endl;
        // sw << t2.fi << " " << t2.se << endl;
        // sw << t3.fi << " " << t3.se << endl;
        if (fabs(t1.fi - floor(t1.fi)) > 1e-10) {
            sw << "No" << endl;
            continue;
        }
        if (fabs(t1.se - floor(t1.se)) > 1e-10) {
            sw << "No" << endl;
            continue;
        }
        if (fabs(t2.fi - floor(t2.fi)) > 1e-10) {
            sw << "No" << endl;
            continue;
        }
        if (fabs(t2.se - floor(t2.se)) > 1e-10) {
            sw << "No" << endl;
            continue;
        }
        if (fabs(t3.fi - floor(t3.fi)) > 1e-10) {
            sw << "No" << endl;
            continue;
        }
        if (fabs(t3.se - floor(t3.se)) > 1e-10) {
            sw << "No" << endl;
            continue;
        }
        pair<int, int> s1 = {(int)(t1.fi + 0.5), (int)(t1.se + 0.5)};
        pair<int, int> s2 = {(int)(t2.fi + 0.5), (int)(t2.se + 0.5)};
        pair<int, int> s3 = {(int)(t3.fi + 0.5), (int)(t3.se + 0.5)};
        if (dis(s1, s2) == 1 && dis(s2, s3) == 1 && dis(s1, s3) == 1) {
            // sw << s1.fi << " " << s1.se << endl;
            // sw << s2.fi << " " << s2.se << endl;
            // sw << s3.fi << " " << s3.se << endl;
            // s1.fi %= 2;
            // s1.se %= 2;
            // s2.fi %= 2;
            // s2.se %= 2;
            // s3.fi %= 2;
            // s3.se %= 2;
            // s1.fi += 2;
            // s1.se += 2;
            // s2.fi += 2;
            // s2.se += 2;
            // s3.fi += 2;
            // s3.se += 2;
            // s1.fi %= 2;
            // s1.se %= 2;
            // s2.fi %= 2;
            // s2.se %= 2;
            // s3.fi %= 2;
            // s3.se %= 2;
            if ((s1.fi - s1.se + 3) % 3 == 0 && (s2.fi - s2.se + 3) % 3 == 1 && (s3.fi - s3.se + 3) % 3 == 2)
                sw << "Yes" << endl;
            else
                sw << "No" << endl;
        } else
            sw << "No" << endl;
    }
    return 0;
}
