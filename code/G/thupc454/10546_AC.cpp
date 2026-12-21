#include <bits/stdc++.h>
#define rep(i, x, y) for (int i = (x); i <= (y); ++i)
#define drep(i, x, y) for (int i = (x); i >= (y); --i)
#define pb push_back
#define pii pair<int, int>
#define fi first
#define se second
#define ALL(A) (A).begin(), (A).end()
#define fastio ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ep emplace_back
using namespace std;
using i64 = long long; using u64 = unsigned long long; using db = double; using lb = double;
template<typename T> inline void cmin(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> inline void cmax(T &x, const T &y) { x = x > y ? x : y; }
const int N = 3e5 + 5;
int n, m, k, S, fa[N];
struct edge { int u, v, w; } E[N];
vector<int> G[N], H[N], Q;
int f[N], g[N];
inline void bfs(int *a, vector<int> S, vector<int> *G) {
    queue<int> q;
    for(int x : S) a[x] = 1, q.push(x);
    while(q.size()) {
        int u = q.front(); q.pop();
        for(int v : G[u]) if(!a[v]) q.push(v), a[v] = 1;
    }
}
inline int find(int x) {
    if(fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}
inline bool mrg(int x, int y) {
    x = find(x), y = find(y);
    if(x == y) return 0;
    return fa[x] = y, 1;
}
int main() {
    fastio; cin >> n >> m;
    rep(i, 1, n + 1) fa[i] = i;
    rep(i, 1, m) {
        int u, v, w; cin >> u >> v >> w;
        E[i] = {u, v, w};
        G[u].ep(v), H[v].ep(u);
    }
    cin >> S >> k;
    Q.resize(k);
    for(int &x : Q) cin >> x;
    bfs(f, {S}, G), bfs(g, Q, H);
    for(int x : Q) if(f[x]) mrg(x, n + 1);
    sort(E + 1, E + 1 + m, [&](const edge &x, const edge &y) { return x.w > y.w; });
    i64 sum = 0;
    rep(i, 1, m) {
        auto [u, v, w] = E[i];
        if(f[u] && g[v] && !mrg(u, v)) sum += w;
    }
    cout << sum << '\n';
    return 0;
}