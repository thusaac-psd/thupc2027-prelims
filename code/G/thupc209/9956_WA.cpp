#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <set>
#include <vector>

#include <cstddef>
#include <cstdint>

namespace cp::inline defs
{

using i8 = std::int8_t;
using u8 = std::uint8_t;
using i16 = std::int16_t;
using u16 = std::uint16_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;
using isize = std::ptrdiff_t;
using usize = std::size_t;
using f32 = float;
using f64 = double;

#define DEF_I(t) \
    inline t operator""_##t(unsigned long long x) { return (t)x; }
#define DEF_F(t) \
    inline t operator""_##t(long double x) { return (t)x; }
DEF_I(i8) DEF_I(i16) DEF_I(i32) DEF_I(i64) DEF_I(i128) DEF_I(isize)
DEF_I(u8) DEF_I(u16) DEF_I(u32) DEF_I(u64) DEF_I(u128) DEF_I(usize)
DEF_F(f32) DEF_F(f64)
#undef DEF_I
#undef DEF_F
}  // namespace cp::inline defs

using namespace cp::defs;
using std::cin, std::cout;

#ifdef DADALZY
constexpr i32 MAXN = 2e3, MAXM = 4e3;
#else
constexpr i32 MAXN = 3e5, MAXM = 6e5;
#endif
constexpr i64 INF = 4e18;

struct Edge {
    i32 u, v;
    i64 w;
};
i32 n, m, S, L, E[MAXN + 5];
Edge e[MAXM + 5];
std::vector<std::pair<i32, i32>> G[MAXN + 5], Gr[MAXN + 5];

bool viss[MAXN + 5], vise[MAXN + 5], done[MAXM + 5];
std::set<i32> in[MAXN + 5], out[MAXN + 5];

void add_edge(i32 id, i32 u, i32 v, i64 w) {
    e[id] = {u, v, w};
    G[u].emplace_back(v, id);
    Gr[v].emplace_back(u, id);
    out[u].insert(id);
    in[v].insert(id);
}

void bfs(std::vector<std::pair<i32, i32>> G[], i32 s, bool vis[]) {
    std::queue<i32> q;
    q.push(s);
    vis[s] = true;
    while (!q.empty()) {
        i32 u = q.front();
        q.pop();
        for (auto& [v, id]: G[u]) {
            if (vis[v]) continue;
            vis[v] = true;
            q.push(v);
        }
    }
}

void solve() {
    cin >> n >> m;
    for (i32 i = 1; i <= m; i++) {
        i32 u, v, w;
        cin >> u >> v >> w;
        add_edge(i, u, v, w);
    }
    cin >> S >> L;
    bfs(G, S, viss);
    for (i32 i = 1; i <= L; i++) {
        cin >> E[i];
        bfs(Gr, E[i], vise);
    }
    for (i32 i = 1; i <= m; i++) {
        if (!viss[e[i].u] || !vise[e[i].v]) e[i].w = 0;
    }
    n++;
    for (i32 i = 1; i <= L; i++) add_edge(++m, E[i], n, INF);
    add_edge(++m, n, S, 0);

    std::vector<i32> ord(m);
    i64 ans = 0;
    std::iota(ord.begin(), ord.end(), 1);
    std::sort(ord.begin(), ord.end(), [&](i32 x, i32 y) {
        return e[x].w < e[y].w;
    });
    std::queue<i32> q;
    auto pushe = [&](i32 id) {
        in[e[id].v].erase(id);
        out[e[id].u].erase(id);
        done[id] = true;
        if (in[e[id].u].size() + out[e[id].u].size() == 1) q.push(e[id].u);
        if (in[e[id].v].size() + out[e[id].v].size() == 1) q.push(e[id].v);
    };
    for (auto& i: ord) {
        if (done[i]) continue;
        ans += e[i].w;
        assert(ans < INF);
        pushe(i);
        while (!q.empty()) {
            i32 u = q.front();
            q.pop();
            if (in[u].size() == 1) pushe(*in[u].begin());
            if (out[u].size() == 1) pushe(*out[u].begin());
        }
    }
    cout << ans << '\n';
}

int main() {
#ifndef DADALZY
    std::ios::sync_with_stdio(false);
    cin.tie(nullptr);
#endif
    solve();
    return 0;
}