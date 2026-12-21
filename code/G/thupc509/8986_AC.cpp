#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
const int N = 300005;
int n, m, s, l, fa[N];
bool vis[N], vis_r[N];
vector<tuple<int, int, int>> edges;
vector<int> g[N], gr[N];
vector<int> q;
void dfs(int u){
    vis[u] = true;
    for(int v: g[u]) if(!vis[v]) dfs(v);
}
void dfs_r(int u){
    vis_r[u] = true;
    for(int v: gr[u]) if(!vis_r[v]) dfs_r(v);
}
int get(int x){
    if(fa[x] == x) return x;
    return fa[x] = get(fa[x]);
}
void unite(int x, int y){
    fa[get(x)] = get(y);
}
int main(){
    ios::sync_with_stdio(false), cin.tie(nullptr);
    cin >> n >> m;
    for(int i = 0, x, y, w; i < m; i++){
        cin >> x >> y >> w;
        edges.emplace_back(w, x, y);
        g[x].push_back(y), gr[y].push_back(x);
    }
    cin >> s >> l;
    dfs(s);
    q.resize(l);
    for(int &x: q) cin >> x, dfs_r(x);
    sort(edges.begin(), edges.end(), greater<>());
    ll ans = 0;
    iota(fa + 1, fa + n + 2, 1);
    for(int x: q) unite(x, n + 1);
    for(int i = 1; i <= n; i++) vis[i] &= vis_r[i];
    for(auto [w, x, y]: edges){
        if(!vis[x] || !vis[y]) continue;
        if(get(x) == get(y)) ans += w;
        unite(x, y);
    }
    cout << ans;
    return 0;
}