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
int h[N * 2], e[N * 4], ne[N * 4], idx;
void adde(int a, int b) { e[idx] = b, ne[idx] = h[a], h[a] = idx++; }
ll mx[N * 2], mn[N * 2];
int deg[N * 2];
ll ans;
pair<ll, ll> update(ll x, ll mx, ll mn) {
    if (x > n) return mp(mx, mn);
    ll b = a[x];
    ll now = b + mx - mn;
    if (now <= 0) mx += abs(now);
    else mn += now;
    return mp(mx, mn);
}
void dfs(int x, int fa) {
    mx[x] = mn[x] = 0;
    for (int i = h[x]; ~i; i = ne[i]) {
        int j = e[i]; if (j == fa) continue;
        dfs(j, x); mx[x] = max(mx[x], mx[j]), mn[x] = max(mn[x], mn[j]);
    }
    auto d = update(x, mx[x], mn[x]);
    mx[x] = d.x, mn[x] = d.y;
}
ll pmx[N * 2], pmn[N * 2], smx[N * 2], smn[N * 2];
void dfs1(int x, int fa, ll fmx, ll fmn) {
    ll Mx = fmx, Mn = fmn;
    vector<int> son;
    for (int i = h[x]; ~i; i = ne[i]) {
        int j = e[i]; if (j == fa) continue;
        son.push_back(j), pmx[j] = Mx, pmn[j] = Mn;
        Mx = max(Mx, mx[j]), Mn = max(Mn, mn[j]);
    }
    pair<ll, ll> tot = update(x, Mx, Mn);
    ans = min(ans, tot.x + tot.y);
    reverse(range(son));
    Mx = fmx, Mn = fmn;
    for (auto j : son) {
        smx[j] = Mx, smn[j] = Mn;
        Mx = max(Mx, mx[j]), Mn = max(Mn, mn[j]);
    }
    for (int i = h[x]; ~i; i = ne[i]) {
        int j = e[i]; if (j == fa) continue;
        auto now = update(x, max(pmx[j], smx[j]), max(pmn[j], smn[j]));
        dfs1(j, x, now.x, now.y);
    }
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1; cin >> T;
    while (T--) {
        ans = 1e18;
        cin >> n; For(i, 1, n) cin >> a[i];
        For(i, 1, n * 2) h[i] = -1; idx = 0;
        For(i, 1, n * 2) deg[i] = 0;
        For(i, 1, n - 1) {
            int u, v; cin >> u >> v;
            adde(u, i + n), adde(i + n, u);
            adde(v, i + n), adde(i + n, v);
            deg[u]++, deg[v]++;
        }
        dfs(1, 0);
        dfs1(1, 0, 0, 0);
        cout << ans << '\n';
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