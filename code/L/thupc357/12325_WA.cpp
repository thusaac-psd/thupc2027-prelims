#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
// typedef __int128 i128;
typedef pair<int, int> pii;
const int N = 2e3 + 10, mod = 1e9 + 7;
template<typename T>
void debug(const T &t) { cout << t << endl; }
template<typename Type, typename... Types>
void debug(const Type& arg, const Types&... args) {
    cout << arg << ' ';
    debug(args...);
}
#ifdef LOCAL
#define dbg(...) cout << "[" << #__VA_ARGS__ << "]: ", debug(__VA_ARGS__)
#else
#define dbg(...) 1
#endif
namespace Loop1st {
int n, k, rt, idx, L[N], R[N], a[N], dis[N][N];
map<int, int> s[N], r[N];
ll f[N], ans, t[N], y[N];
vector<int>e[N];
void dfs0(int RT,int u,int fa){
    for(int v:e[u]){
        if(v==fa) continue;
        dis[RT][v]=dis[RT][u]+1;
        dfs0(RT, v,u);
    }
    return;
}
void dfs1(int u, int fa) {
    L[u] = ++idx;
    for (int v : e[u]) if (v != fa) dfs1(v, u);
    R[u] = idx;
}
ll qpow(ll a, ll b) {
    ll res = 1;
    for (; b; b >>= 1, a = a * a % mod) if (b & 1) res = res * a % mod;
    return res;
}
void dfs(int u, int fa) {
    if (k == 0) f[u] += (u != rt && a[u] - a[rt] == dis[u][rt]), dbg(rt, u, f[u]);
    else {
        for (int v : e[u]) if (v != fa) {
            int d = a[rt] + dis[rt][u] + k / 2;
            if (L[u] <= L[v] && R[v] <= R[u]) t[v] = s[v][d] - r[u][d];
            else t[v] = r[v][d] - s[u][d];
            // f[u] = f[u] * (v 方向的子树的点，到 u 距离为 k/2 的点 x，a[x] - a[rt] = dis(rt, u) + k / 2) % mod;
            t[v] += 1;
            f[u] = f[u] * t[v] % mod;
            dbg(rt, u, v, t[u], f[u]);
        }
    }
    for (int v : e[u]) if (v != fa) {
        if (k != 0) f[v] = f[u] * qpow(t[v], mod - 2) % mod;
        else f[v] = f[u];
        dfs(v, u);
    }
    if (u != rt && a[u] - a[rt] == dis[u][rt] - k) dbg(rt, u, f[u]), ans = (ans + f[u]) % mod;
}
void Main(int tc) {
    ans = 0;
    idx = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) e[i].clear(), s[i].clear(), r[i].clear();
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=n;i++){
        dis[i][i]=0;
        dfs0(i,i,0);
    }
    dfs1(1, 0);
    if (k > 0 || k & 1) {
        ans=n;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(abs(a[i]-a[j])==dis[i][j]+k)
                    ans++;
        ans%=mod;
        return cout << ans << '\n', void();
    }

    // if (k == 0) {
    //     ans = 0;
    //     for (int u = 1; u <= n; u++) for (int w = 1; w <= n; w++) if (a[w] - a[u] == dis[u][w]) {
    //         ans = (ans + pw[dis[u][w] - 1]) % mod;
    //     }
    //     return cout << ans << '\n', void();
    // }
    k = -k;
    for (int u = 1; u <= n; u++) {
        for (int v = 1; v <= n; v++) if (L[u] <= L[v] && R[v] <= R[u]) {
            if (dis[u][v] == k / 2) s[u][a[v]]++;
        } else if (dis[u][v] == k / 2) r[u][a[v]]++;
    }

    for (int u = 1; u <= n; u++) {
        rt = u; f[u] = 1;
        dfs(u, 0);
        dbg(ans);
    }
    cout << ans << '\n';
}

}
int main() {
    // freopen("data.in", "r", stdin);
    // freopen("data.out", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    double st = clock();
    int T = 1;
    cin >> T;
    for (int tc = 1; tc <= T; tc++) Loop1st::Main(tc);
    cerr << "Time = " << fixed << setprecision(10) << 1. * (clock() - st) / CLOCKS_PER_SEC << '\n';
    return 0;
}