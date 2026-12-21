#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;

#define rep(i, a, b) for (int i = (a) ; i <= (b) ; i ++)
#define per(i, a, b) for (int i = (a) ; i >= (b) ; i --)

const int N = 2e5 + 10;
const int mod = 1e9 + 7;

ll x[4], y[4], u[4], v[4];
pll e[3], f[3];

ll cr(ll a, ll b, ll c, ll d) { return a * d - b * c; }

void solve() {
    rep(i, 1, 3) cin >> x[i] >> y[i];
    rep(i, 1, 3) cin >> u[i] >> v[i];
    e[0] = {x[2] - x[3], y[2] - y[3]};
    e[1] = {x[3] - x[1], y[3] - y[1]};
    e[2] = {x[1] - x[2], y[1] - y[2]};
    f[0] = {u[2] - u[3], v[2] - v[3]};
    f[1] = {u[3] - u[1], v[3] - v[1]};
    f[2] = {u[1] - u[2], v[1] - v[2]};
    sort(e, e + 3), sort(f, f + 3);
    rep(i, 0, 2) if (e[i] != f[i]) return cout << "No\n", void();
    ll ax = x[2] - x[1], ay = y[2] - y[1];
    ll bx = x[3] - x[1], by = y[3] - y[1];
    ll cx = u[1] - x[1], cy = v[1] - y[1];
    ll d = cr(ax, ay, bx, by), p = cr(cx, cy, bx, by), q = cr(ax, ay, cx, cy);
    if (p % d || q % d || (p / d - q / d) % 3) cout << "No\n";
    else cout << "Yes\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;
    while (t--) solve();
}