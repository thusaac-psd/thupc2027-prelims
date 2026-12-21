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
    int T; cin >> T;
    while (T--)
    {
        int n, m, i, j;
        cin >> n;
        vector<ll> a(n);
        ll d = 0;
        for (ll &x : a) cin >> x, d = gcd(d, x);
        for (ll &x : a) x /= d;
        ll s = reduce(all(a), 0ll);
        n = m = 0;
        while (s % 2 == 0) ++n, s /= 2;
        while (s % 3 == 0) ++m, s /= 3;
        vector c(n + 1, vector<vector<int>>(m + 1));
        if (s != 1) { cout << "No\n"; continue; }
        {
            for (int i = 0; i < a.size(); i++)
            {
                ll x = a[i];
                int y = 0, z = 0;
                while (x % 2 == 0) x /= 2, ++y;
                while (x % 3 == 0) x /= 3, ++z;
                if (x != 1) goto no;
                c[y][z].push_back(i);
            }
            if (0)
            {
            no:
                cout << "No\n";
                continue;
            }
        }
        // dbg(n, m);
        vector<vector<int>> ans;
        for (i = 0; i <= n; i++)
        {
            for (j = m; j >= 0; j--) if ((c[i][j].size() & 1) || i == n)
            {
                int k = j - 1, req = 3, mn = 1e9;
                if (i == n && c[i][m].size()) break;
                while (k >= 0 && req <= 1e8)
                {
                    int d = min<int>(req, c[i][k].size());
                    req = 3 * (req - d);
                    if (req == 0)
                    {
                        d /= 3;
                        while (d--)
                        {
                            ans.emplace_back(c[i][k].end() - 3, c[i][k].end());
                            c[i][k + 1].push_back(*min_element(all(ans.back())));
                            c[i][k].pop_back(); c[i][k].pop_back(); c[i][k].pop_back();
                        }
                        while (++k < j)
                        {
                            assert(c[i][k].size() % 3 == 0);
                            while (c[i][k].size())
                            {
                                ans.emplace_back(c[i][k].end() - 3, c[i][k].end());
                                c[i][k + 1].push_back(*min_element(all(ans.back())));
                                c[i][k].pop_back(); c[i][k].pop_back(); c[i][k].pop_back();
                            }
                        }
                        break;
                    }
                    --k;
                }
                if (req) goto no2;
                if (i == n) break;
                j = k + 1;
            }
            if (i == n) break;
            for (j = 0; j <= m; j++) while (c[i][j].size())
            {
                ans.emplace_back(c[i][j].end() - 2, c[i][j].end());
                c[i + 1][j].push_back(*min_element(all(ans.back())));
                c[i][j].pop_back(); c[i][j].pop_back();
            }
        }
        cout << "Yes\n";
        cout << ans.size() << '\n';
        for (auto &v : ans)
        {
            cout << v.size();
            assert((v.size() == 3 || v.size() == 2) && set(all(v)).size() == v.size());
            for (int x : v) cout << ' ' << x + 1, assert(a[x] == a[v[0]] && a[x]);
            int y = *min_element(all(v));
            a[y] *= v.size();
            for (int x : v) if (x != y) a[x] = 0;
            cout << '\n';
        }
        assert(count(all(a), 0) == a.size() - 1);
        continue;
    no2:cout << "No\n";
    }
}
