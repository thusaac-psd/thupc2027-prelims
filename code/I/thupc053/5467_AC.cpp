#include <bits/stdc++.h>
using namespace std;
#define int long long
// clang-format off
#define I inline
#define fr(i, s, e)  for (int i = (s); i <= (e); i++)
#define dfr(i, s, e) for (int i = (s); i >= (e); i--)
#define mem(a, b)    memset(a, b, sizeof(a))
#define fi first
#define se second
#define pb emplace_back
#define endl '\n'
template<class T>I int zi(T x){return (int)(x);}
#define pii pair<int,int>
using ll = long long;using ull = unsigned long long;using ld = long double;template <typename T1, typename T2>ostream &operator<<(ostream &os, const pair<T1, T2> &p) { return os << '(' << p.first << ',' << p.second << ')'; }template < typename... Args > void cr(Args... args) {ostringstream oss;((oss << args << " "), ...);cout << oss.str() << '\n';}
// clang-format on
[[maybe_unused]] const ll inf = 0x3f3f3f3f3f3f3f3fLL;

pair< int, int > solve(int a, int b, int c, int d, int e, int f) {
    return {(c * e - b * f) / (a * e - b * d), (a * f - c * d) / (a * e - b * d)};
}
void solve() {
    int x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    int u1, v1, u2, v2, u3, v3;
    cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    int dx1 = x3 - x1, dy1 = y3 - y1, dx2 = x2 - x1, dy2 = y2 - y1;
    auto zh = [&](int x, int y) -> pair< int, int > {
        return solve(dx1, dx2, x - x1, dy1, dy2, y - y1);
    };
    int px1, py1, px2, py2, px3, py3;
    tie(px1, py1) = zh(u1, v1), tie(px2, py2) = zh(u2, v2), tie(px3, py3) = zh(u3, v3);
#define test(i) \
    if (u##i != x1 + px##i * dx1 + py##i * dx2 || v##i != y1 + px##i * dy1 + py##i * dy2) return cout << "No\n", void();
    test(1);
    test(2);
    test(3);
    // cr(px1, py1, px2, py2, px3, py3);
    // cr(zh(x2, y2));
    if (max({px1, px2, px3}) - min({px1, px2, px3}) != 1 || max({py1, py2, py3}) - min({py1, py2, py3}) != 1) return cout << "No\n", void();
    // cr((py2 - px2), (py3 - px3), (py1 - px1));
    if (((py2 - px2) % 3 + 3) % 3 != 1 || ((py3 - px3) % 3 + 3) % 3 != 2 || ((py1 - px1) % 3 + 3) % 3 != 0) return cout << "No\n", void();
    cout << "Yes\n";
}
signed main() {
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}