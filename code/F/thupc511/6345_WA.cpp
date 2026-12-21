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
#include "CP_header/debug.h"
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

void solve()
{
    int n;
    cin >> n;
    ll sum = 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i], sum += a[i];
    // dbg(n, a, sum);
    set<pair<ll, int>> s;
    
    for (int i = 1; i <= n; ++i)
    {
        s.insert({a[i], i});
        if (sum % a[i] != 0) { cout << "No\n"; return ;}
        ll c = sum / a[i];
        while (c % 3 == 0) c /= 3;
        while (c % 2 == 0) c /= 2;
        if (c != 1) 
        {
            cout << "No\n";
            return ;
        }
    }
    vector<tuple<int, int, int>> o;
    while (s.size() > 1)
    {
        vector<int> id;
        auto [v, i] = *s.begin(); s.erase(s.begin());
        id.push_back(i);
        while (s.size() && s.begin() -> first == v)
        {
            id.push_back(s.begin() -> second);
            s.erase(s.begin());
        }
        // dbg(v, id);
        if (id.size() % 3 == 0)
        {
            for (int i = 0; i < id.size(); i += 3)
                o.push_back({id[i], id[i + 1], id[i + 2]}), s.insert({v * 3, id[i]});
            
        }
        else if (id.size() % 2 == 0)
        {
            for (int i = 0; i < id.size(); i += 2)
                o.push_back({-1, id[i], id[i + 1]}), s.insert({v * 2, id[i]});
        }
        else 
        {
            cout << "No\n";
            return ;
        }
    }
    cout << "Yes\n";
    
    cout << o.size() << '\n';
    for (auto [i, j, k] : o)
    {
        if (i == -1) cout << "2 " << j << " " << k << "\n";
        else cout << "3 " << i << " " << j << " " << k << "\n";
    }
}
int main()
{
    ios::sync_with_stdio(0); cin.tie(0);
    cout << fixed << setprecision(15);
    int T;
    cin >> T;
    while (T--) solve();
}
