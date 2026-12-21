#include<bits/stdc++.h>
using namespace std;
#define int long long
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef unsigned __int128 ui128;
typedef array<ll, 2> _pair;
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
_pair trans(_pair a, _pair b, _pair c) {
    return {b[0] + c[0] - a[0], b[1] + c[1] - a[1]};
}
void solve() {
    _pair a, b, c;
    cin >> a[0] >> a[1] >> b[0] >> b[1] >> c[0] >> c[1];
    set<array<_pair, 3>> s;
    queue<array<_pair, 3>> q;
    s.ins({a, b, c});
    q.push({a, b, c});
    while (s.size() <= 100) {
        auto [a, b, c] = q.front(); q.pop();
        auto x = trans(a, b, c), y = trans(b, a, c), z = trans(c, b, a);
        if (s.find({x, b, c}) == s.end()) {
            s.ins({x, b, c});
            q.push({x, b, c});
        }
        if (s.find({a, y, c}) == s.end()) {
            s.ins({a, y, c});
            q.push({a, y, c});
        }
        if (s.find({a, b, z}) == s.end()) {
            s.ins({a, b, z});
            q.push({a, b, z});
        }

    }
    set<array<_pair, 3>> t;
    map<array<_pair, 3>, array<_pair, 3>> tmp;
    map<array<_pair, 3>, set<_pair>> mp;
    auto _a = a;
    for (auto&[a, b, c] : s) {
        array<_pair, 3> x = {_pair{0, 0}, {b[0] - a[0], b[1] - a[1]}, {c[0] - a[0], c[1] - a[1]}};
        if (tmp.find(x) == tmp.end()) {
            tmp[x] = {a, b, c}; t.ins({a, b, c}); 
        }
        mp[tmp[x]].ins({a[0] - tmp[x][0][0], a[1] - tmp[x][0][1]});
        // cout << "S_true :"  << a[0] << ' ' << a[1] << ' ' << b[0] << ' ' << b[1] << ' ' << c[0] << ' ' << c[1] << '\n';
        // cout << "S :"  << x[0][0] << ' ' << x[0][1] << ' ' << x[1][0] << ' ' << x[1][1] << ' ' << x[2][0] << ' ' << x[2][1] << '\n';
        
    }
    // cout << "T: " << t.size() << '\n';
    _pair d, e, f;
    cin >> d[0] >> d[1] >> e[0] >> e[1] >> f[0] >> f[1];
    for (auto&[a, b, c] : t) {
        // cout << a[0] << ' ' << a[1] << ' ' << b[0] << ' ' << b[1] << ' '<< c[0] << ' ' << c[1] << '\n';
        int gx = 0, gy = 0;
        auto _b = *mp[{a, b, c}].begin();
        auto [fu, fv] = _b;
        int lsx = 0, lsy = 0, del = 0;
        for (auto&[u, v] : mp[{a, b, c}]) {
            // cout << "pos: " << u << ' ' << v << '\n';
            if (fu == u) {
                lsy = __gcd(lsy, v - fv);
            }
            else {
                /*
            (fu, fv)
            (u, v)
                */
                del = fv - v;
                gx = __gcd(gx, u - fu), gy = __gcd(gy, lsy);
                fu = u, fv = v;
                lsx = lsy = 0;
            }
        }
        gx = abs(gx), gy = abs(gy);
        fu = _b[0], fv = _b[1];
        for (auto&[u, v] : mp[{a, b, c}]) {
            // cout << "pos: " << u << ' ' << v << '\n';
            if (fu != u) {
                /*
            (fu, fv)
            (u, v)
                */
                if (fu - u == gx) {
                    del = fv - v; break;
                }
                fu = u, fv = v;
            }
        }
        del %= gy;
        _pair x{d[0] - a[0], d[1] - a[1]}, y{e[0] - b[0], e[1] - b[1]}, z{f[0] - c[0], f[1] - c[1]};
        if (x != y || y != z || x != z) continue;
        // cout << "G : " << gx << ' ' << gy << '\n';
        /*
         % gy
        */
        if (gx == 0 || gy == 0) {
            cout << "NO\n"; return;
        }
        if (x[0] % gx == 0 && (x[1] + x[0] / gx * del) % gy == 0) {
            cout << "YES\n"; return;
        }

        // cout << "\n\n\n";
    }
    cout << "NO\n";
    // cout << "MP : \n";
    // cout << mp.size() << '\n';
    // for (auto&[x, y] : mp) {
    //     cout << "mp\n";
    // }
    // cout << "\n\n\n\n";
}
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    // freopen("1.in", "r", stdin);
    // freopen("1.out", "w", stdout);
    forT();
    return 0;
}/*
10
0 0 1 0 0 1
0 0 1 0 0 1
*/