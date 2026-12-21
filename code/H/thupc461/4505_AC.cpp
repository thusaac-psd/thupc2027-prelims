#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> pii;
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define eb emplace_back

const ll N = 2e6 + 5;
const ll inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll n;
ll a[N], deg[N];
ll idx[N]; //邻居异或和

ll qq[N];
ll p[N], q[N]; // mx mx2

inline void insrt(int x, ll v) {
    if (v > p[x]) {
        q[x] = p[x];
        p[x] = v;
    }
    else if (v > q[x])
        q[x] = v;
}

void slv() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        deg[i] = idx[i] = 0;
        p[i] = q[i] = 0;
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        deg[u]++, deg[v]++;
        idx[u] ^= v, idx[v] ^= u;
    }
    int l = 1, r = 0;
    for (int i = 2; i <= n; i++)
        if (deg[i] == 1)
            qq[++r] = i;
    while (l <= r) {
        int y = qq[l++], x = idx[y];
        // cerr << "!(" << x << ',' << y << "):";
        ll u = max(a[y], 0ll) - max(a[x], 0ll);
        ll v = max(-a[y], 0ll) - max(-a[x], 0ll);
        if (u < v)
            swap(u, v);
        // cerr << u << ',' << v << '\n';
        insrt(x, p[y] + u);
        insrt(x, q[y] + v);
        deg[x]--;
        idx[x] ^= y;
        if (x != 1 && deg[x] == 1)
            qq[++r] = x;
    }
    // for (int i = 1; i <= n; i++)
    //     cerr << "? " << p[i] << ' ' << q[i] << '\n';
    cout << abs(a[1]) + p[1] + q[1] << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    ll T = 1;
    cin >> T;
    while (T--)
        slv();
    cerr << "time use:" << 1. * clock() / CLOCKS_PER_SEC << '\n';
    return 0;
}