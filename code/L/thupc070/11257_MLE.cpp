#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;

using ll = long long;
const int N = 4010, M = (1 << 25) + 10, mod = 1e9 + 7;
int n, k, dep[N], rt, f[N], ans, a[N];
vector<int> edge[N];
void Add(int &a, int b) {(a += b) >= mod ? (a -= mod) : a;}
int add(int a, int b)   {return (a += b) >= mod ? (a -= mod) : a;}
void dfs(int x, int pa) {
    if(x != rt) {
        f[x] = f[pa];
        if(dep[x] == a[x] - a[rt]) {
            Add(ans, f[x]);
            f[x] = 2ll * f[x] % mod;
        }
    }
    for(int y : edge[x]) if(y != pa) {
        dep[y] = dep[x] + 1;
        dfs(y, x);
    }
}
namespace work {
int deg[N], id[N], h[M];
ll g[N], book[M];
vector<int> edg[N], grp[N];
unordered_map<ll, int> f;
template<typename T>
void clr(T &x)  {T y;   x.swap(y);}
int dfs(ll x)
{
    if(!x)  return 1;
    if(f.find(x) != f.end())    return f[x];
    ll i = x & (-x);
    return f[x] = add(dfs(x - i), dfs(x & g[__lg(i) + 1]));
}
int work(int num)
{
    int res = 0, mid = (num + 1) >> 1;
    h[0] = 1, book[0] = (1 << mid) - 1;
    for(int i = 1; i < (1 << mid); ++i)
    {
        int x = i & (-i);
        h[i] = add(h[i - x], h[i & g[__lg(x) + 1]]);
    }
    for(int i = 1; i < 1 << (num - mid); ++i)
    {
        int x = i & (-i), ord = __lg(x) + 1 + mid;
        if(book[i - x] == -1)   book[i] = -1;
        else    book[i] = (g[ord] & (ll(i) << mid)) == (ll(i ^ x) << mid) ? (book[i - x] & g[ord]) : -1;
    }
    for(int i = 0; i < 1 << (num - mid); ++i)
        if(book[i] >= 0)    res = add(res, h[book[i]]);
    return res;
}
void Dfs(int x, int pa) {
    dep[x] = dep[pa] + 1;
    for(int y : edge[x])
        if(y != pa) Dfs(y, x);
}
void sol() {
    for(int i = 1; i <= n; ++i) edg[i].clear(), grp[i].clear();
    for(int i = 1; i <= n; ++i) {
        dep[0] = 0, Dfs(i, 0);
        for(int j = i + 1; j <= n; ++j) 
            if(dep[j] - 1 + k == abs(a[j] - a[i]))  grp[i].pb(j), grp[j].pb(i);
    }
    for(int i = 1; i <= n; ++i)
        for(int x : grp[i])    
            if(grp[i].size() < grp[x].size() || (grp[i].size() == grp[x].size() && i < x))  edg[i].pb(x);
    // for(int i = 1; i <= n; ++i)
    //     for(int x : edg[i]) cerr << i << " " << x << "\n";
    for(int x = 1; x <= n; ++x) {
        int cur = 0;
        for(int y : edg[x])    id[y] = ++cur, g[cur] = 0;
        for(int y : edg[x])    
            for(int i : edg[y])    if(id[i])   g[id[y]] |= 1ll << (id[i] - 1), g[id[i]] |= 1ll << (id[y] - 1);
        // Add(ans, work(cur));
        clr(f);
        Add(ans, dfs((1ll << cur) - 1));
        // cerr << x << " : " << cur << " " << ans << "\n";
        for(int y : edg[x])    id[y] = 0;
    }
    cout << ans << '\n';
}
}
void mian() {
    cin >> n >> k, ans = 0;
    for(int i = 1; i <= n; ++i) edge[i].clear(), f[i] = 0;
    for(int i = 1, u, v; i < n; ++i)    cin >> u >> v, edge[u].pb(v), edge[v].pb(u);
    for(int i = 1; i <= n; ++i) cin >> a[i];
    if(k == 0) {
        for(int i = 1; i <= n; ++i) {
            rt = i, dep[i] = 0, f[i] = 1;
            dfs(i, 0);
        }
        cout << add(ans, n) << "\n";
        return;
    }
    work::sol();
}
int main() {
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