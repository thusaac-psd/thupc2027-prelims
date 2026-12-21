#include <bits/stdc++.h>
#define all(x) x.begin (), x.end ()
#define x first
#define y second
using namespace std;
using ll = long long;
using db = double;
using u64 = unsigned long long;
const ll INF = ll (1e18) + 7;
const int inf = 1e9 + 7;
const int N = 2e5 + 7;

template <typename T>
inline void cmax (T &a, const T &b) {if (a < b) a = b;}
template <typename T>
inline void cmin (T &a, const T &b) {if (a > b) a = b;}

mt19937_64 rd (time (0));

vector rnd (N, u64 (0));

void init () {
    for (int i = 0; i < N; i++) rnd[i] = rd ();
}

void solve () {
    int n; cin >> n;

    vector ans (0, pair (0, 0));

    if (n % 2 == 1) {
        for (int i = 1; i <= n / 2; i++) ans.emplace_back (i, i + n / 2);
        ans.emplace_back (n / 2, n / 2);
    }
    else {
        for (int i = 1; i <= n / 2; i++) ans.emplace_back (i, i + n / 2 - 1);
    }

    cout << ans.size () << '\n';
    for (auto [v, u] : ans) cout << v << ' ' << u << '\n';
    cout.flush ();

    string s; cin >> s;

    u64 w = 0;
    for (int i = 0; i < s.size (); i++) if (s[i] == '1')
        w ^= rnd[i];

    vector c (n + 1, u64 (0));
    for (int i = 0; i < ans.size (); i++) c[ans[i].x] ^= rnd[i], c[ans[i].y + 1] ^= rnd[i];

    for (int i = 1; i <= n; i++) c[i] ^= c[i - 1];

    // cerr << w << '\n';
    // for (int i = 1; i <= n; i++) cerr << c[i] << ' '; cerr << '\n';

    for (int i = 1; i <= n; i++) if (c[i] == w) {
        cout << i << endl;
        return ;
    }
}

int main () {
#ifndef ONLINE_JUDGE
    freopen ("1.in", "r", stdin);
    freopen ("my.out", "w", stdout);
#endif
    ios :: sync_with_stdio (0);
    cin.tie (0), cout.tie (0);

    init ();

    int c, t = 1;
    // cin >> t;
    for (int i = 1; i <= t; i++) {
        solve ();
    }

    return 0;
}