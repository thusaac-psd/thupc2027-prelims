#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
typedef long long ll;
const int N = 2e6 + 5;
int n;
ll a[N];
int h[N], e[N * 2], ne[N * 2], idx;
void adde(int a, int b) { e[idx] = b, ne[idx] = h[a], h[a] = idx++; }
ll mx[N], mn[N];
int deg[N];
ll ans;
void dfs(int x, int fa) {
    ll mxn = 0, xsecn = 0, mnn = 0, nsecn = 0;
    for (int i = h[x]; ~i; i = ne[i]) {
        int j = e[i]; if (j == fa) continue;
        dfs(j, x);
        if (mx[j] > mxn) xsecn = mxn, mxn = mx[j];
        else xsecn = max(xsecn, mx[j]);
        if (mn[j] < mnn) nsecn = mnn, mnn = mn[j];
        else nsecn = min(nsecn, mn[j]);
    }
    // ll now = a[x] + mxn - mnn;
    // mx[x] = mxn, mn[x] = mnn;
    // if (now > 0) mn[x] -= now;
    // else mx[x] -= now;
    if (fa) {
        ll now = a[x] + mxn + mnn;
        mx[x] = mxn, mn[x] = mnn;
        if (now > 0) mn[x] -= now;
        else mx[x] -= now;
    } else {
        mx[x] = xsecn, mn[x] = nsecn;
        ll now = a[x] + nsecn + xsecn;
        if (now > 0) mn[x] -= now;
        else mx[x] -= now;
        ans += max(0ll, mxn - mx[x]);
        ans += max(0ll, mn[x] - mnn);
    }
    //cerr << x << ": " << mx[x] << ' ' << mn[x] << '\n';
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1; cin >> T;
    while (T--) {
        ans = 0;
        cin >> n; For(i, 1, n) cin >> a[i];
        For(i, 1, n) h[i] = -1; idx = 0;
        For(i, 1, n) deg[i] = 0;
        For(i, 1, n - 1) {
            int u, v; cin >> u >> v;
            adde(u, v), adde(v, u);
            deg[u]++, deg[v]++;
        }
        if (n == 2) {
            if (a[1] >= 0 && a[2] >= 0) {
                cout << max(a[1], a[2]) << '\n';
                continue;
            }
            if (a[1] <= 0 && a[2] <= 0) {
                cout << -min(a[1], a[2]) << '\n';
                continue;
            }
            cout << abs(a[1]) + abs(a[2]) << '\n';
            continue;
        }
        if (n == 1) {
            cout << abs(a[1]) << '\n';
            continue;
        }
        int rt = 1;
        For(i, 1, n) if (deg[i] > 1) {
            rt = i; break;
        }
        dfs(rt, 0);
        cout << ans + mx[rt] - mn[rt] << '\n';
    }
    return 0;
}
/*
1
10
0 0 0 0 1 1 1 1 1 1
1 2
1 3
1 4
2 5
5 6
3 7
7 8
4 9
9 10
*/