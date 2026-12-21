#include <bits/extc++.h>

namespace puzzle {

using i32 = int32_t;
using u32 = uint32_t;
using u64 = uint64_t;
using std::cin, std::cout;

u32 t, n;
std::vector<i32> a;
std::vector<u64> dis;
std::vector<std::vector<u32>> g;

u32 dfs(u32 u, u32 p) {
    u32 end = u;
    for (dis[u] = dis[p] + abs(a[u] - a[p]); u32 v : g[u])
        if (u32 w; v ^ p && dis[w = dfs(v, u)] > dis[end]) end = w;
    return dis[u] += abs(a[u]) * (end == u), end;
}

void solve() {
    for (cin.tie(0)->sync_with_stdio(0), cin >> t; t-- && cin >> n; g.clear()) {
        for (a.resize(n), g.resize(n), dis.resize(n); i32 &x : a) cin >> x;
        for (u32 u, v; --n; cin >> u >> v, g[--u].push_back(--v), g[v].push_back(u));
        dis[0] = abs(a[0]);
        u32 u = dfs(0, 0);
        dis[u] = abs(a[u]), cout << dis[dfs(u, u)] / 2 << '\n';
    }
}

} // namespace puzzle

int main() { puzzle::solve(); }