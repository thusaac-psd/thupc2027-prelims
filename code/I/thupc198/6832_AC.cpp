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
#define double frac<i64, i128>

template <typename T = int, typename P = i64>
struct frac {
    T u, v;
    static const P Z = 1;
    static P gcd(const P a, const P b) { return b ? gcd(b, a % b) : a; }
    frac() { u = v = 0; }
    frac(T f) { u = f, v = 1; };
    frac(T x, T y) {
        u = x / gcd(x, y), v = y / gcd(x, y);
        if (v < 0) v = -v, u = -u;
    }
    bool operator<(const frac o) const { return Z * u * o.v < Z * o.u * v; }
    bool operator>(const frac o) const { return Z * u * o.v > Z * o.u * v; }
    bool operator<=(const frac o) const { return Z * u * o.v <= Z * o.u * v; }
    bool operator>=(const frac o) const { return Z * u * o.v >= Z * o.u * v; }
    bool operator==(const frac o) const { return u == o.u && v == o.v; }
    friend frac operator+(const frac r, const frac o) {
        P a = Z * r.u * o.v + Z * o.u * r.v, b = Z * r.v * o.v;
        return {T(a / gcd(a, b)), T(b / gcd(a, b))};
    }
    friend frac operator-(const frac r, const frac o) {
        P a = Z * r.u * o.v - Z * o.u * r.v, b = Z * r.v * o.v;
        return {T(a / gcd(a, b)), T(b / gcd(a, b))};
    }
    friend frac operator*(const frac r, const frac o) {
        P a = Z * r.u * o.u, b = Z * r.v * o.v;
        return {T(a / gcd(a, b)), T(b / gcd(a, b))};
    }
    friend frac operator/(const frac r, const frac o_) {
        auto o = o_;
        if (o.u < 0) o.v = -o.v, o.u = -o.u;
        P a = Z * r.u * o.v, b = Z * r.v * o.u;
        return {T(a / gcd(a, b)), T(b / gcd(a, b))};
    }
    void operator+=(const frac o) const { *this = *this + o; };
    void operator-=(const frac o) const { *this = *this - o; };
    void operator*=(const frac o) const { *this = *this * o; };
    void operator/=(const frac o) const { *this = *this / o; };
    double val() { return 1.0 * u / v; }
};

pair<double, double> calc(int u, int v, int a, int b, int c, int d) {
    return make_pair(double(v * b - u * d) / double(b * c - a * d),
                     double(u * c - v * a) / double(b * c - a * d));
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
        // sw << x2 << " " << y2 << endl;
        // sw << x3 << " " << y3 << endl;
        // sw << u1 << " " << v1 << endl;
        // sw << u2 << " " << v2 << endl;
        // sw << u3 << " " << v3 << endl;
        auto t1 = calc(u1, v1, x2, x3, y2, y3);
        auto t2 = calc(u2, v2, x2, x3, y2, y3);
        auto t3 = calc(u3, v3, x2, x3, y2, y3);
        // sw << t1.fi.u << " " << t1.se.u << endl;
        // sw << t2.fi.u << " " << t2.se.u << endl;
        // sw << t3.fi.u << " " << t3.se.u << endl;
        // sw << t1.fi.v << " " << t1.se.v << endl;
        // sw << t2.fi.v << " " << t2.se.v << endl;
        // sw << t3.fi.v << " " << t3.se.v << endl;
        if (t1.fi.v != 1) {
            sw << "No" << endl;
            continue;
        }
        if (t1.se.v != 1) {
            sw << "No" << endl;
            continue;
        }
        if (t2.fi.v != 1) {
            sw << "No" << endl;
            continue;
        }
        if (t2.se.v != 1) {
            sw << "No" << endl;
            continue;
        }
        if (t3.fi.v != 1) {
            sw << "No" << endl;
            continue;
        }
        if (t3.se.v != 1) {
            sw << "No" << endl;
            continue;
        }
        pair<int, int> s1 = {t1.fi.u, t1.se.u};
        pair<int, int> s2 = {t2.fi.u, t2.se.u};
        pair<int, int> s3 = {t3.fi.u, t3.se.u};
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
            if (((s1.fi - s1.se) % 3 + 3) % 3 == 0 && ((s2.fi - s2.se) % 3 + 3) % 3 == 1 &&
                ((s3.fi - s3.se) % 3 + 3) % 3 == 2)
                sw << "Yes" << endl;
            else
                sw << "No" << endl;
        } else
            sw << "No" << endl;
    }
    return 0;
}
