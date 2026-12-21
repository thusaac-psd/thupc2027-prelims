#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define rep(i, a, b) for (int i = (a) ; i <= (b) ; i ++)
#define per(i, a, b) for (int i = (a) ; i >= (b) ; i --)

const int N = 1e7 + 10;
const int mod = 1e9 + 7;

int n;

int a[N];

vector < pair < int, int > > e[N];

ll ans = 0;

ll g[N];

void dfs (int p, int f) {
    ll mx = 0, se = 0;

    for (auto [t, v] : e[p]) {
        if (t == f) continue;

        dfs (t, p);

        if (g[t] + v > mx) se = mx, mx = g[t] + v;
        else if (g[t] + v > se) se = g[t] + v; 
    }

    ans = max (ans, mx + se), g[p] = mx;
}

void solve() {
    cin >> n; ans = 0;
    rep (i, 1, n) cin >> a[i];

    rep (i, 1, 3 * n) e[i].clear ();

    rep (i, 2, n) {
        int f, t; cin >> f >> t;

        e[f].push_back ({t, abs(a[f] - a[t])});
        e[t].push_back ({f, abs(a[f] - a[t])});
    }

    rep (i, 1, n)  
        e[i].push_back ({n + i, abs (a[i])}), 
        e[n + i].push_back ({i, abs (a[i])}),
        e[i].push_back ({2 * n + i, abs (a[i])}),
        e[2 * n + i].push_back ({i, abs (a[i])});

    dfs (1, 0);

    cout << ans / 2 << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;
    while (t--) solve();
}