#include <bits/stdc++.h>
#define int __int128
using namespace std;

// const int N = ;
// const int V = ;
// const int mod = ;
typedef unsigned us;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair <int, int> pii;
typedef vector <int> vi;
typedef vector <pii> vpi;
typedef vector <ll> vl;
template <class T> using pq = priority_queue <T>;
template <class T> using pqg = priority_queue <T, vector <T>, greater <T> >;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)

#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pb push_back

template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b, 0); }
template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b, 0); }

#define LB(k) ((k) & -(k))
#define ppc __builtin_popcount
#define ppcl __builtin_popcountll
#define clz __builtin_clz
#define clzl __builtin_clzll
#define ctz __builtin_ctz
#define ctzl __builtin_ctzll
#define ffs __builtin_ffs
#define ffsl __builtin_ffsll
#define prty __builtin_parity
#define prtyl __builtin_parityll
#define all(x) x.begin(), x.end()
#define All(x, n) x + 1, x + n + 1
#define rall(x) x.rbegin(), x.rend()
#define GSM accumulate
#define PSM partial_sum
#define DIF adjacent_difference
#define ilv inline void
#define ili inline int

namespace IO {
    // char buf[1 << 23], *p1 = buf, *p2 = buf;
    // #define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2) ? EOF : *p1++)
    template <class T> void rd(T &a, unsigned c = 0, unsigned f = 0) {
        while (c = getchar(), c < 48 || c > 57) f |= c == '-';
        for (a = 0; c >= 48 && c <= 57; c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
        f && (a = -a);
    }
    template <class T> void wrt(T x) { if (x < 0) putchar('-'), x = -x; if (x > 9) wrt(x / 10); putchar(x % 10 ^ 48); }
} using IO::rd; using IO::wrt;

struct vec { int a, b, c; };
vec operator+ (vec a, vec b) { return {a.a + b.a, a.b + b.b, (a.c + b.c) % 3}; }
vec operator- (vec a, vec b) { return {a.a - b.a, a.b - b.b, (a.c - b.c + 3) % 3}; }
vec operator* (vec a, int b) { return {a.a * b, a.b * b, (a.c * b % 3 + 3) % 3}; }
bool operator== (vec a, vec b) { return a.a == b.a && a.b == b.b && a.c == b.c; }

int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }

vec a[3], b[3], c[3];

int B(vec a0, vec a1, vec a2, vec b0, vec b1, vec b2, int du) {
    vec A = a0 - b0, B = a1 - b1, C = a2 - b2;
    if (!(A == B && B == C)) return 0;
    // cout << b0.a << " " << b0.b << " " << b1.a << " " << b1.b << " " << b2.a << " " << b2.b << " " << du << endl;
    vec dif = b0 - a0; dif.c = du;
    c[0] = a1 - a0, c[1] = a2 - a0, c[2] = a1 - a2;
    c[0].c = 2;
    c[1].c = 1;
    c[2].c = 1;
    // cout << dif.a << "   " << dif.b << "  " << dif.c << endl;
    rep(i, 1, 2) {
        while (c[i].a) {
            int k = c[0].a / c[i].a;
            c[0] = c[0] - c[i] * k;
            swap(c[0], c[i]);
        }
    }
    rep(i, 0, 2) {
        if (i == 1 || i == 0 && c[i].a) continue;
        while (c[i].b) {
            int k = c[1].b / c[i].b;
            c[1] = c[1] - c[i] * k;
            swap(c[1], c[i]);
        }
    }
    rep(i, 0, 1) {
        if (i == 0 && c[i].a || i == 1 && c[i].b) continue;
        if (c[i].c) swap(c[i], c[2]);
        while (c[i].c) c[i] = c[i] + c[2];
    }
    // rep(i, 0, 2) cout << c[i].a << "    " << c[i].b << "   " << c[i].c << endl;
    rep(i, 0, 2) {
        if (c[i].a) {
            int k = dif.a / c[i].a;
            dif = dif - c[i] * k;
        }
    }
    rep(i, 0, 2) {
        if (c[i].b && !c[i].a) {
            int k = dif.b / c[i].b;
            dif = dif - c[i] * k;
        }
    }
    rep(i, 0, 2) {
        if (c[i].c && !c[i].a && !c[i].b) dif.c = 0;
    }
    return dif == vec{0, 0, 0};
}
int A(vec a0, vec a1, vec a2, vec b0, vec b1, vec b2) {
    int ans = 0;
    ans |= B(a0, a1, a2, b0, b1, b2, 0);
    ans |= B(a0, a1, a2, b1, b2, b0, 1);
    ans |= B(a0, a1, a2, b2, b0, b1, 2);
    return ans;
}
void solve() {
    rep(i, 0, 2) rd(a[i].a), rd(a[i].b);
    rep(i, 0, 2) rd(b[i].a), rd(b[i].b);
    int ans = 0;
    ans |= A(a[0], a[1], a[2], b[0], b[1], b[2]);
    ans |= A(a[0], a[1], a[2], b[0], b[1], b[0] + b[1] - b[2]);
    ans |= A(a[0], a[1], a[2], b[0], b[0] + b[2] - b[1], b[2]);
    ans |= A(a[0], a[1], a[2], b[1] + b[2] - b[0], b[1], b[2]);
    puts(ans ? "Yes" : "No");
}
signed main() {
    int T = 1;
    if (1) rd(T);
    while (T--) solve();
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

1
0 0 1 0 0 1
1 0 2 0 1 1
*/