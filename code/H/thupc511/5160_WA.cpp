// 如果所有跨度的最大公约数大于1，世界被分裂，绝对无解
#include "bits/stdc++.h"
using namespace std;
using ui = unsigned; using db = long double; using ll = long long; using ull = unsigned long long;
template<class T1, class T2> istream &operator>>(istream &cin, pair<T1, T2> &a) { return cin >> a.first >> a.second; }
template <std::size_t Index = 0, typename... Ts> typename std::enable_if<Index == sizeof...(Ts), void>::type tuple_read(std::istream &is, std::tuple<Ts...> &t) { }
template <std::size_t Index = 0, typename... Ts> typename std::enable_if < Index < sizeof...(Ts), void>::type tuple_read(std::istream &is, std::tuple<Ts...> &t) { is >> std::get<Index>(t); tuple_read<Index + 1>(is, t); }
template <typename... Ts>std::istream &operator>>(std::istream &is, std::tuple<Ts...> &t) { tuple_read(is, t); return is; }
template<class T1> istream &operator>>(istream &cin, valarray<T1> &a);
template<class T1> istream &operator>>(istream &cin, vector<T1> &a) { for (auto &x : a) cin >> x; return cin; }
template<class T1> istream &operator>>(istream &cin, valarray<T1> &a) { for (auto &x : a) cin >> x; return cin; }
template<class T1, class T2> bool cmin(T1 &x, const T2 &y) { if (y < x) { x = y; return 1; } return 0; }
template<class T1, class T2> bool cmax(T1 &x, const T2 &y) { if (x < y) { x = y; return 1; } return 0; }
template<class T1> vector<T1> range(T1 l, T1 r, T1 step = 1) { assert(step > 0); int n = (r - l + step - 1) / step, i; vector<T1> res(n); for (i = 0; i < n; i++) res[i] = l + step * i; return res; }
template<class T1> basic_string<T1> operator*(const basic_string<T1> &s, int m) { auto r = s; m *= s.size(); r.resize(m); for (int i = s.size(); i < m; i++) r[i] = r[i - s.size()]; return r; }
using lll = __int128;
using ulll = __uint128_t;
istream &operator>>(istream &cin, lll &x) { bool flg = 0; x = 0; static string s; cin >> s; if (s[0] == '-') flg = 1, s = s.substr(1); for (char c : s) x = x * 10 + (c - '0'); if (flg) x = -x; return cin; }
ostream &operator<<(ostream &cout, lll x) { static char s[60]; if (x < 0) cout << '-', x = -x; int tp = 1; s[0] = '0' + (x % 10); while (x /= 10) s[tp++] = '0' + (x % 10); while (tp--) cout << s[tp]; return cout; }
istream &operator>>(istream &cin, ulll &x) { bool flg = 0; x = 0; static string s; cin >> s; for (char c : s) x = x * 10 + (c - '0'); if (flg) x = -x; return cin; }
ostream &operator<<(ostream &cout, ulll x) { static char s[60]; int tp = 1; s[0] = '0' + (x % 10); while (x /= 10) s[tp++] = '0' + (x % 10); while (tp--) cout << s[tp]; return cout; }
#if !defined(ONLINE_JUDGE)&&defined(LOCAL)
#include "my_header/debug.h"
#else
#define dbg(...) 0
#endif
template<class T1, class T2> ostream &operator<<(ostream &cout, const pair<T1, T2> &a) { return cout << a.first << ' ' << a.second; }
template<class T1, class T2> ostream &operator<<(ostream &cout, const vector<pair<T1, T2>> &a) { for (auto &x : a) cout << x << '\n'; return cout; }
template<class T1> ostream &operator<<(ostream &cout, vector<T1> a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << ' ' << a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const valarray<T1> &a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << ' ' << a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<valarray<T1>> &a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << '\n' << a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<vector<T1>> &a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << '\n' << a[i]; return cout; }
#define all(x) (x).begin(),(x).end()
#define print(...) cout<<format(__VA_ARGS__)
#define println(...) cout<<format(__VA_ARGS__)<<'\n'
#define err(...) cerr<<format(__VA_ARGS__)
#define errln(...) cerr<<format(__VA_ARGS__)<<'\n'
#define func(name, ret, ...) function<ret(__VA_ARGS__)> name = [&]( __VA_ARGS__ )
int main()
{
    ios::sync_with_stdio(0); cin.tie(0);
    cout << fixed << setprecision(15);
    int T;
    cin >> T;
    while (T--)
    {
        int n, i, j;
        cin >> n;
        vector<vector<int>> e(n + 1);
        vector<ll> inc(n + 1), dec(n + 1), a(n + 1);
        vector<char> ed(n + 1);
        ll ans = 0;
        for (i = 1; i <= n; i++) cin >> a[i];
        for (i = 1; i < n; i++)
        {
            int u, v;
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        function<void(int)> dfs = [&](int u) {
            ed[u] = 1;
            for (int v : e[u]) if (!ed[v])
            {
                dfs(v);
            }
            ll mxinc1 = 0, mxinc2 = 0, mxdec1 = 0, mxdec2 = 0;
            for (int v : e[u]) if (!ed[v])
            {
                if (cmax(mxinc2, inc[v]) && mxinc1 < mxinc2) swap(mxinc1, mxinc2);
                if (cmax(mxdec2, dec[v]) && mxdec1 < mxdec2) swap(mxdec1, mxdec2);
            }
            inc[u] = mxinc2;
            dec[u] = mxdec2;
            ans += inc[u] + dec[u];
            a[u] += inc[u] - dec[u];
            mxinc1 -= mxinc2;
            mxdec1 -= mxdec2;
            if (a[u] > 0)
            {
                ll d = min(a[u], mxdec1);
                mxdec1 -= d;
                a[u] -= d;
                dec[u] += d;
                ans += d;
            }
            else
            {
                ll d = min(-a[u], mxinc1);
                mxinc1 -= d;
                a[u] += d;
                inc[u] += d;
                ans += d;
            }
            if (a[u] > 0) dec[u] += a[u], ans += a[u];
            else if (a[u] < 0) inc[u] -= a[u], ans -= a[u];
            else
            {
                cmin(mxinc1, mxdec1);
                ans += mxinc1;
                inc[u] += mxinc1;
                dec[u] += mxinc1;
            }
            for (int v : e[u]) if (!ed[v]) ans -= min(inc[u], inc[v]) + min(dec[u], dec[v]);
            ed[u] = 0;
        };
        dfs(1);
        cout << ans << '\n';
    }
}
