#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<int> vec;
constexpr int N = 300005;
int n, m;
int x[N], y[N], w[N], id[N];
vec adj[N], jda[N];
int v0[N], v1[N];
bool ok[N];
void dfs(int p, int *vis, vec *adj) {
    if (vis[p])
        return ;
    vis[p] = 1;
    for (int v : adj[p])
        dfs(v, vis, adj);
}
int f[N];
inline int find(int x) {
    return f[x] == x ? x : f[x] = find(f[x]);
}
int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> x[i] >> y[i] >> w[i];
        id[i] = i;
        adj[x[i]].emplace_back(y[i]), jda[y[i]].emplace_back(x[i]);
    }
    int s, L;
    cin >> s >> L;
    dfs(s, v0, adj);
    for (int i = 1; i <= L; i++) {
        int x;
        cin >> x;
        ok[x] = 1;
        dfs(x, v1, jda);
    }
    for (int i = 1; i <= n; i++)
        f[i] = i;
    sort(id + 1, id + m + 1,  [&](int u, int v) {return w[u] > w[v];});
    ll res = 0;
    for (int I = 1; I <= m; I++) {
        int i = id[I];
        // cerr << i << ' ' << x[i] << ',' << y[i] << ' ' << v0[x[i]] << ',' << v1[y[i]] << '\n';
        if (!v0[x[i]] || !v1[y[i]])
            continue;
        int u = find((ok[x[i]] ? 0 : x[i])), v = find((ok[y[i]] ? 0 : y[i]));
        if (u == v) {
            res += w[i];
        } else {
            f[u] = v;
        }
    }
    cout << res << '\n';
    return 0;
}