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
const int N = 65, M = 21;

template <typename T>
inline void cmax (T &a, const T &b) {if (a < b) a = b;}
template <typename T>
inline void cmin (T &a, const T &b) {if (a > b) a = b;}

void init () {

}

void solve () {
    int n; cin >> n;
    vector a (n, 0ll);
    for (auto &v : a) cin >> v;

    ll g = a[0], sum = 0;
    for (auto v : a) g = gcd (g, v);
    for (auto &v : a) v /= g, sum += v;

    // for (auto v : a) cerr << v << ' '; cerr << '\n';

    for (auto v : a) if (v != 1 && (sum % v || (v % 2 && v % 3))) {
        cout << "No\n";
        return ;
    }

    // cerr << sum << '\n';

    int x = 0, y = 0;
    while (sum % 2 == 0) x++, sum /= 2;
    while (sum % 3 == 0) y++, sum /= 3;

    vector cnt (x + 1, vector (y + 1, 0));
    vector c (x + 1, vector (y + 1, vector (0, 0)));
    for (int i = 0; i < n; i++) {
        int v = a[i], x = 0, y = 0;
        while (v % 2 == 0) x++, v /= 2;
        while (v % 3 == 0) y++, v /= 3;
        cnt[x][y]++;
        c[x][y].push_back (i);
    }

    vector t (y + 1, 0); t[y] = 1;
    vector res (0, tuple (0, 0, 0, 0));
    for (int i = x; i >= 0; i--) {
        vector vec (0, tuple (0, 0, 0, 0));

        for (int j = 0; j < y; j++) {
            t[j] -= cnt[i][j];
            if (t[j] < 0) {
                int w = (abs (t[j]) + 2) / 3;
                t[j] += w * 3; t[j + 1] -= w;
                vec.emplace_back (i, j, 3, w);
                // cerr << i << ' ' << j << " : " << w << '\n';
            }
        }

        t[y] -= cnt[i][y];
        if (t[y] < 0) {cout << "No\n"; return ;}
        if (*max_element (all(t)) > n) {cout << "No\n"; return ;}
        // for (auto v : t) cerr << v << ' ';
        // cerr << '\n';

        reverse (all(vec));
        // res.insert (res.end (), all(vec));
        for (auto &v : vec) res.push_back (v);

        int maxn = 0;
        for (int j = 0; j <= y; j++) {
            if (t[j]) res.emplace_back (i - 1, j, 2, t[j]);
            t[j] *= 2;
            cmax (maxn, t[j]);
        }

        if (maxn == 0) {cout << "No\n"; return ;}
    }

    reverse (all(res));
    vector ans (0, vector (0, 0));
    for (auto [v, u, w, d] : res) while (d--) {
        // cerr << v << ' ' << u << ' ' << w << '\n';
        vector vec (1, w);
        for (int i = 0; i < w; i++) {
            vec.push_back (c[v][u].back ());
            c[v][u].pop_back ();
        }

        stable_sort (vec.begin () + 1, vec.end ());
        ans.push_back (vec);
        // for (auto v : vec) cerr << v << ' ';
        // cerr << '\n';

        if (w == 3) c[v][u + 1].push_back (vec[1]);
        else c[v + 1][u].push_back (vec[1]);
    }

    cout << "Yes\n" << ans.size () << '\n';
    for (auto &vec : ans) {
        cout << vec[0] << ' ';
        for (int x = 1; x < vec.size (); x++) cout << vec[x] + 1 << ' ';
        cout << '\n';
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
    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve ();
    }

    return 0;
}