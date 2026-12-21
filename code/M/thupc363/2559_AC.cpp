#include <bits/stdc++.h>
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
    template <class T> void rd(T &a, unsigned c = 0) {
        while (c = getchar(), c < 48 || c > 57);
        for (a = 0; c >= 48 && c <= 57; c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
    }
    template <class T> void wrt(T x) { if (x > 9) wrt(x / 10); putchar(x % 10 ^ 48); }
} using IO::rd; using IO::wrt;



void solve() {
    puts("Mirror");
}
int main() {
    int T = 1;
    if (0) rd(T);
    while (T--) solve();
}