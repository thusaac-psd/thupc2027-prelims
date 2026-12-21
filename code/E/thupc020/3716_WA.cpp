#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef unsigned __int128 ui128;
typedef array<int, 2> _pair;
typedef array<ll, 2> _pairll;
const int inf = 0x3f3f3f3f;
const ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;
#define forT() int _; for (cin >> _; _--; solve())
#define pb push_back
#define ins insert
#define For(i, l, r) for (auto i = (l); i <= (r); ++i)
#define Rep(i, r, l) for (auto i = (r); i >= (l); --i)
template<typename T> inline void cmax(T& x, const T& y) { x = max(x, y); }
template<typename T> inline void cmin(T& x, const T& y) { x = min(x, y); }
template<typename T> inline T _abs(const T& x) { return x >= 0 ? x : -x; }
inline int Log(ll x) { return 63 ^ __builtin_clzll(x); }
inline int popcnt(ll x) { return __builtin_popcountll(x); }
template<typename T> inline T lowbit(T x) { return x & (-x); }
inline int gc() { return getchar(); }
inline int pc(int x) { return putchar(x); }
template<typename T> inline T highbit(T x) { return x == 0 ? 0 : T(1) << Log(x); }
inline void read(string& s) { char c = gc(); s = "";
    while (isspace(c)) c = gc();
    while (c != EOF && !isspace(c)) s.pb(c), c = gc();
}
template<typename T> inline void read(T& x) { bool f = x = 0; char c = gc(); 
    while (!isdigit(c)) f = c == '-', c = gc();
    while (isdigit(c)) x = x * 10 + c - 48, c = gc(); x = f ? -x : x;
}
template<typename... T> inline void read(T&... y) { (read(y), ...); }
template<typename T> inline void write(T x, int ed = -1) { if (x < 0) pc('-');
    static char cc[40]; int i = 0;
    do cc[i++] = x % 10; while (x /= 10); 
    while (i--) pc(_abs(cc[i]) + '0');
    if (~ed) pc(ed);
}
void solve() {
    int n; cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    For (i, 1, m) {
        cout << i << ' ' << i + m - 1 << endl;
    }
    string s; cin >> s;
    s = " " + s;
    int ans;
    if (s[1] == '1') {
        ans = 0;
        For (i, 1, m - 1) if (s[i] == '1') ans = i;
    } 
    else {
        ans = n;
        Rep (i, m - 1, 1) {
            if (s[i] == '1') ans = i + m - 1;
        }
    }
    cout << ans << endl;
}
signed main() {
    solve();
    return 0;
}