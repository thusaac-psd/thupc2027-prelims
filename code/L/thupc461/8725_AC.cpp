#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> pii;
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define eb emplace_back

const ll N = 2005, mod = 1e9 + 7;
const ll inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;

int n, k, h, rt;
ll a[N];
vector<int> e[N];

int stk[N]; //stk[i]:当前路径上深度为i的点
int c[N]; //x子树内挂在fa[x]上的可选点个数
ll f[N];
void dfs(int x, int pr, int dep) {
    stk[dep] = x;
    c[x] = 0;
    bool ok = a[x] - a[rt] == dep + k && mkp(a[x], x) > mkp(a[rt], rt);
    if (ok && h > 0)
        c[stk[dep - h + 1]]++;
    ll p = 1, g = 0;
    for (auto i: e[x])
        if (i != pr) {
            dfs(i, x, dep + 1);
            g = (g * (c[i] + 1) + p * f[i]) % mod;
            p = p * (c[i ]+ 1) % mod;
        }
    if (h == -1) //至多选俩
        f[x] = g + ok;
    else if (h == 0)
        f[x] = ok ? (2 * g + 1) % mod : g;
    else
        f[x] = (p + g - 1 + mod) % mod; 
}

void slv() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++)
        e[i].clear();
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        e[u].pb(v);
        e[v].pb(u);
    }
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    h = (k > 0 || k % 2 != 0) ? -1 : -k / 2;
    ll ans = 0;
    for (rt = 1; rt <= n; rt++) {
        dfs(rt, 0, 0);
        (ans += f[rt] + 1) %= mod;
    }
    cout << ans << '\n';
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