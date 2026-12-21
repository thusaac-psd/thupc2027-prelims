#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define int long long
using namespace std;

using ll = long long;
const int N = 3000010;
int n, m;
ll f[N][2], ans, a[N];
vector<int> edge[N];
void dfs(int x, int pa) {
    vector<ll> add, del;
    for(int y : edge[x])    if(y != pa) dfs(y, x), add.pb(f[y][0]), del.pb(f[y][1]);
    int m = add.size();
    sort(add.begin(), add.end()), sort(del.begin(), del.end());
    reverse(add.begin(), add.end()), reverse(del.begin(), del.end());
    if(m == 0) {
        if(a[x] < 0)    f[x][0] = -a[x];
        else    f[x][1] = a[x];
        return;
    }
    ll p = m > 1 ? add[1] : 0, q = m > 1 ? del[1] : 0;
    f[x][0] = p, f[x][1] = q;
    a[x] += p, a[x] -= q;
    add[0] -= p, del[0] -= q;
    if(a[x] < 0) {
        ans += del[0], f[x][0] += -a[x];
        if(add[0] > -a[x])  ans += add[0] + a[x];
    }
    else {
        ans += add[0], f[x][1] += a[x];
        if(del[0] > a[x])   ans += del[0] - a[x];
    }
}
void mian() {
    cin >> n, ans = 0;
    for(int i = 1; i <= n; ++i) edge[i].clear(), f[i][0] = f[i][1] = 0;
    for(int i = 1; i <= n; ++i) cin >> a[i];
    for(int i = 1, u, v; i < n; ++i)    cin >> u >> v, edge[u].pb(v), edge[v].pb(u);
    dfs(1, 0);
    cout << ans + f[1][0] + f[1][1] << "\n";
}
signed main() {
    #ifdef Kelly
        freopen("in", "r", stdin);
        freopen("out", "w", stdout);
        freopen("err", "w", stderr);
    #endif
    ios::sync_with_stdio(false), cin.tie(nullptr);
    int T = 1;  cin >> T;
    while(T--)  mian();
    return 0;
}