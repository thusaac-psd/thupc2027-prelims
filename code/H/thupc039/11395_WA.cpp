#include <algorithm>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>

using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;

namespace data_structure {
struct dsu {
    std::vector<size_t> fa;
    dsu(uint n) : fa(n) { std::iota(fa.begin(), fa.end(), 0); }
    void push_back() { fa.push_back(fa.size()); }
    void resize(size_t sz) {
        while (fa.size() < sz) {
            push_back();
        }
    }
    size_t find_root(size_t p) {
        if (fa[p] == p) {
            return p;
        }
        else {
            return fa[p] = find_root(fa[p]);
        }
    }
    bool is_same(size_t x, size_t y) { return find_root(x) == find_root(y); }
    void merge(size_t x, size_t y) {
        size_t rx = find_root(x), ry = find_root(y);
        if (rx != ry) {
            fa[rx] = ry;
        }
        return;
    }
};
} // namespace data_structure

namespace solve {
const uint npos = -1;
namespace solve1 {
struct tree {
    std::vector<std::vector<uint>> e;

    /**
     * 好像有点大。
     */

    std::vector<int> a;

    std::vector<uint> fval;
    data_structure::dsu d;
    std::vector<uint> cnt;
    std::vector<std::vector<uint>> nds;

    /**
     * 反正永远是向者 y 合并。
     *
     * 我们让 y 是深度最小的节点即可。
     */

    uint merge(uint x, uint y) {
        x = d.find_root(x);
        y = d.find_root(y);
        d.merge(x, y);
        cnt[y] += cnt[x];
        cnt[y] -= 2;

        if (nds[y].size() < nds[x].size()) {
            std::swap(nds[x], nds[y]);
        }

        for (auto &&i : nds[x]) {
            nds[y].push_back(i);
        }

        return y;
    }

    std::vector<uint> fa;

    std::vector<int> dist;
    std::vector<bool> fixed;

    std::vector<std::vector<uint>> rts;
    std::vector<std::vector<uint>> lmerge;

    ull solve() {
        ull ans = 0;
        for (size_t i = 0; i < dist.size(); i++) {
            std::vector<uint> fin;
            for (auto &&j : rts[i]) {
                if (fa[j] != npos) {
                    uint crt = d.find_root(fa[j]);

                    if (fixed[crt] || fval[crt] > i) {
                        continue;
                    }

                    ans += dist[i] - dist[fval[crt]];

                    merge(j, fa[j]);
                    fval[d.find_root(j)] = i;
                }
            }

            for (auto &&j : lmerge[i]) {
                if (fixed[j]) {
                    continue;
                }
                ans += dist[i] - dist[fval[j]];
                merge(j, fa[j]);
            }

            std::vector<uint> frts;

            for (auto &&j : rts[i]) {
                frts.push_back(d.find_root(j));
            }

            std::sort(frts.begin(), frts.end());
            frts.resize(std::unique(frts.begin(), frts.end()) - frts.begin());

            for (auto &&j : frts) {
                fval[j] = i;
                if (cnt[j] < 2) {
                    fixed[j] = true;
                    // 哦需要给 cnt--。
                    // 是不是其实暴力做即可。毕竟是均摊的。

                    for (auto &&x : nds[j]) {
                        for (auto &&y : e[x]) {
                            if (!d.is_same(y, j)) {
                                cnt[d.find_root(y)]--;
                            }
                        }
                    }
                }
            }
        }
        return ans;
    }

    std::vector<bool> vis;

    void dfs(uint p) {
        if (p == 0) {
            fa[p] = npos;
        }

        vis[p] = true;

        for (auto &&i : e[p]) {
            if (vis[i]) {
                continue;
            }
            fa[i] = p;
            dfs(i);
        }
    }

    uint index(int x) {
        return std::lower_bound(dist.begin(), dist.end(), x) - dist.begin();
    }

    void prework() {
        dfs(0);
        dist = a;
        std::sort(dist.begin(), dist.end());
        dist.resize(std::unique(dist.begin(), dist.end()) - dist.begin());
        rts.resize(dist.size());
        lmerge.resize(dist.size());

        for (size_t i = 1; i < e.size(); i++) {
            uint f = fa[i];

            if (a[f] > a[i]) {
                lmerge[index(a[f])].push_back(i);
            }
        }

        for (size_t i = 0; i < e.size(); i++) {
            cnt[i] = e[i].size();
            rts[index(a[i])].push_back(i);
            fval[i] = index(a[i]);
            nds[i].push_back(i);
        }

        return;
    }

    tree(uint n)
        : e(n), a(n), fval(n), d(n), cnt(n), nds(n), fa(n), fixed(n), vis(n) {}
};

ull cal(uint n, const std::vector<int> &a,
        const std::vector<std::pair<uint, uint>> &e) {
    tree t(n);
    t.a = a;

    for (size_t i = 0; i < e.size(); i++) {
        uint u = e[i].first, v = e[i].second;
        t.e[u].push_back(v);
        t.e[v].push_back(u);
    }

    t.prework();

    auto cal = [&](const std::vector<ull> &val) {
        std::vector<std::pair<ull, ull>> order;
        std::vector<ull> fval = val;
        data_structure::dsu d(n);

        ull res = 0;

        for (size_t i = 0; i < e.size(); i++) {
            ull u = e[i].first, v = e[i].second;

            order.emplace_back(std::min(val[u], val[v]), i);
        }

        std::sort(order.begin(), order.end(), std::greater<>());

        for (auto &&i : order) {
            ull u = e[i.second].first, v = e[i.second].second;

            ull vu = fval[d.find_root(u)], vv = fval[d.find_root(v)];

            res += std::max(vu, vv) - std::min(vu, vv);

            d.merge(u, v);

            fval[d.find_root(u)] = std::min(vu, vv);
        }

        for (size_t i = 0; i < n; i++) {
            if (d.find_root(i) == i) {
                res += fval[i];
            }
        }

        return res;
    };

    t.solve();

    std::vector<ull> add(n), del(n);

    for (size_t i = 0; i < n; i++) {
        if (t.d.find_root(i) == i) {
            for (auto &&j : t.nds[i]) {
                t.a[j] = t.dist[t.fval[i]];
            }
        }
    }

    for (size_t i = 0; i < n; i++) {
        add[i] = t.a[i] - a[i];
        if (t.a[i] < 0) {
            add[i] += -t.a[i];
            t.a[i] = 0;
        }
    }

    for (size_t i = 0; i < n; i++) {
        del[i] = t.a[i];
    }

    return cal(add) + cal(del);
}
} // namespace solve1
namespace solve2 {
struct tree {
    std::vector<std::vector<ull>> e;
    std::vector<int> a;
    std::vector<bool> vis;
    std::vector<std::array<ull, 2>> dp;

    void dfs(ull p) {
        vis[p] = true;

        if (a[p] > 0) {
            dp[p][0] = a[p];
        }
        else {
            dp[p][1] = -a[p];
        }

        std::vector<ull> zero, one;

        for (auto &&i : e[p]) {
            if (vis[i]) {
                continue;
            }
            dfs(i);
            zero.push_back(dp[i][0]);
            one.push_back(dp[i][1]);
        }

        std::sort(zero.begin(), zero.end(), std::greater<>());
        std::sort(one.begin(), one.end(), std::greater<>());

        while (!zero.empty() && zero.back() <= dp[p][0]) {
            zero.pop_back();
        }

        while (!one.empty() && one.back() <= dp[p][1]) {
            one.pop_back();
        }

        while (zero.size() >= 2) {
            ull detla = zero.back() - dp[p][0];
            dp[p][0] += detla;
            dp[p][1] += detla;
            zero.pop_back();
        }

        while (one.size() >= 2) {
            ull detla = one.back() - dp[p][1];
            dp[p][0] += detla;
            dp[p][1] += detla;
            one.pop_back();
        }

        return;
    }

    tree(ull n) : e(n), a(n), vis(n), dp(n) {}
};

ull cal_b(uint n, const std::vector<int> &a,
          const std::vector<std::pair<uint, uint>> &e) {

    tree t(n);

    t.a = a;

    for (size_t i = 0; i < n - 1; i++) {
        uint u = e[i].first, v = e[i].second;
        t.e[u].push_back(v);
        t.e[v].push_back(u);
    }

    t.dfs(0);

    auto cal = [&](const std::vector<ull> &val) {
        std::vector<std::pair<ull, ull>> order;
        std::vector<ull> fval = val;
        data_structure::dsu d(n);

        ull res = 0;

        for (size_t i = 0; i < e.size(); i++) {
            ull u = e[i].first, v = e[i].second;

            order.emplace_back(std::min(val[u], val[v]), i);
        }

        std::sort(order.begin(), order.end(), std::greater<>());

        for (auto &&i : order) {
            ull u = e[i.second].first, v = e[i.second].second;

            ull vu = fval[d.find_root(u)], vv = fval[d.find_root(v)];

            res += std::max(vu, vv) - std::min(vu, vv);

            d.merge(u, v);

            fval[d.find_root(u)] = std::min(vu, vv);
        }

        for (size_t i = 0; i < n; i++) {
            if (d.find_root(i) == i) {
                res += fval[i];
            }
        }

        return res;
    };

    std::vector<ull> va(n), vb(n);

    for (size_t i = 0; i < n; i++) {
        va[i] = t.dp[i][0];
        vb[i] = t.dp[i][1];
    }

    return cal(va) + cal(vb);
}
} // namespace solve2

void solve() {
    uint n;
    std::cin >> n;

    std::vector<int> a(n);

    for (size_t i = 0; i < n; i++) {
        std::cin >> a[i];
    }

    std::vector<std::pair<uint, uint>> e;

    for (size_t i = 0; i < n - 1; i++) {
        uint u, v;
        std::cin >> u >> v;
        --u, --v;
        e.push_back({u, v});
    }

    ull res = solve1::cal(n, a, e);

    res = std::min(solve2::cal_b(n, a, e), res);

    for (size_t i = 0; i < n; i++) {
        a[i] = -a[i];
    }

    res = std::min(res, solve1::cal(n, a, e));
    res = std::min(solve2::cal_b(n, a, e), res);

    std::cout << res << "\n";
}
} // namespace solve

int main() {
    uint t;
    std::cin >> t;
    while (t--) {
        solve::solve();
    }
    std::cout << std::flush;
}

/**
 * 此题目。
 *
 * 选择一个连通块 +1 或者 -1。
 *
 * 目标是全 0。
 *
 * 反正操作满足交换律。我们不妨钦定一个顺序。
 *
 * 研究一下什么顺序比较有性质。
 *
 * 先加后减？
 *
 * 深度最浅的节点？
 *
 * 之类的。
 *
 * 不会是什么凸优化题目吧。
 *
 * 我思考。
 *
 * 好吧。研究一下先加后减少或者先减后加。
 *
 * 这意味着按照值域分层每层个数和就是减的个数。
 *
 * 或者你从深到浅操作。
 *
 * 考虑树形 dp。
 *
 * 草啊我觉得树形 dp 是没有前途的。
 *
 * 感觉还得是神秘 greedy 啊。
 *
 * 考虑链/菊花。
 *
 * 实际上链是好做的。因为链好像直接做就是答案。你如果有加法的话最多省一次 -1。
 *
 * 无论如何都不赚。
 *
 * 哦。那菊花呢。
 *
 * 实际上菊花要考虑的就比较少了。
 *
 * 首先删掉叶子不会影响连通性。
 *
 * 因此你是不可能再叶子上 +1 的。
 *
 * 那看上去只要有 3 个叶子在就应该直接给根节点 +1。
 *
 * 然后。
 *
 * 呃啊你按照这个直接贪心有没有道理。
 *
 * 找找看周围有几个比自己大的。
 *
 * 然后直接贪心。
 *
 * 可能是有道理的。
 *
 * FH 看上去都有人过了啊。
 *
 * 我研究不明白。去看看 F。
 *
 * 好的 F 有人看了。
 *
 * 简单来说我们按照这个顺序去考虑。
 *
 * 感觉是 dsu 状物啊。
 *
 * 如何证明。
 *
 * 做个启发式合并不是对完了？
 *
 * 证一下吧。
 *
 * 第一步是对目标操作 normalize。
 *
 * 首先直接记录每个位置加了几次。
 *
 * 然后切开来。
 *
 * 次数肯定会变少。
 *
 * 接下来我们从大往小操作。
 *
 * 那每一步肯定是赚的啊。因为之后就完全包含了。
 *
 * 然后全大了根本不会有事。这步如果是亏的肯定是不操作的好啊。
 *
 * 但是一步亏有没有可能给未来带来收益。
 *
 * 我觉得这个贪心对完了！
 *
 * 看上去是不可能的。
 *
 * 我觉得不可能啊。
 *
 * 负数如何处理。
 *
 * 哦你先全提升的到 0。
 *
 * 不对啊大哥。
 *
 * 答案是 2e6 啊。
 *
 * 如何低于 log 方维护。
 *
 * 什么啊难道 log 方就过不了吗。
 *
 * 我再说什么啊。
 *
 * 哦是不是也可以延迟决策啊。
 *
 * 就是你检查父亲节点是否已经 fixed 了。
 *
 * 然后没有就合并。否则就爆。
 *
 * 反正你是从小到大做的。
 */