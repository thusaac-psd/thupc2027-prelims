#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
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
struct tree {
    std::vector<std::vector<uint>> e;
    std::vector<int> a;
    std::vector<bool> vis;
    std::vector<std::array<uint, 2>> dp;

    void dfs(uint p) {
        vis[p] = true;

        if (a[p] > 0) {
            dp[p][0] = a[p];
        }
        else {
            dp[p][1] = -a[p];
        }

        std::vector<uint> zero, one;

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
            uint detla = zero.back() - dp[p][0];
            dp[p][0] += detla;
            dp[p][1] += detla;
            zero.pop_back();
        }

        while (one.size() >= 2) {
            uint detla = one.back() - dp[p][1];
            dp[p][0] += detla;
            dp[p][1] += detla;
            one.pop_back();
        }

        return;
    }

    tree(uint n) : e(n), a(n), vis(n), dp(n) {}
};

void solve() {
    uint n;
    std::cin >> n;

    tree t(n);

    for (size_t i = 0; i < n; i++) {
        std::cin >> t.a[i];
    }

    std::vector<std::pair<uint, uint>> e(n - 1);

    for (size_t i = 0; i < n - 1; i++) {
        uint u, v;
        std::cin >> u >> v;
        --u, --v;

        t.e[u].push_back(v);
        t.e[v].push_back(u);

        e[i] = {u, v};
    }

    t.dfs(0);

    auto cal = [&](const std::vector<uint> &val) {
        std::vector<std::pair<uint, uint>> order;
        std::vector<uint> fval = val;
        data_structure::dsu d(n);

        ull res = 0;

        for (size_t i = 0; i < e.size(); i++) {
            uint u = e[i].first, v = e[i].second;

            order.emplace_back(std::min(val[u], val[v]), i);
        }

        std::sort(order.begin(), order.end(), std::greater<>());

        for (auto &&i : order) {
            uint u = e[i.second].first, v = e[i.second].second;

            uint vu = fval[d.find_root(u)], vv = fval[d.find_root(v)];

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

    std::vector<uint> va(n), vb(n);

    for (size_t i = 0; i < n; i++) {
        va[i] = t.dp[i][0];
        vb[i] = t.dp[i][1];
    }

    std::cout << cal(va) + cal(vb) << "\n";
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
 *
 */