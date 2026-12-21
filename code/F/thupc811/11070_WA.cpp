#include <bits/stdc++.h>

using i64 = long long;
void solve() {
    int n;
    std::cin >> n;
    std::vector<i64> a(n);
    for (auto&& x: a) {
        std::cin >> x;
    }
    i64 s = 0;
    for (auto&& x: a) {
        s += x;
    }
    auto b{a};
    for (auto&& x: b) {
        while (x % 2 == 0) {
            x /= 2;
        }
        while (x % 3 == 0) {
            x /= 3;
        }
    }
    if (std::count(b.begin(), b.end(), b[0]) != n) {
        std::cout << "No\n";
        return;
    }
    auto b0 = b[0];

    for (auto&& x: a) {
        x /= b0;
        if (s % x) {
            std::cout << "No\n";
            return;
        }
    }
    auto s2 = s;
    while (s2 % 2 == 0)
        s2 /= 2;
    while (s2 % 3 == 0)
        s2 /= 3;
    if (s2 > 1) {
        std::cout << "No\n";
        return;
    }

    std::set<i64> st;
    st.insert(-s);

    std::map<i64, i64> cnt, req;
    req[s] = 1;
    for (auto&& x: a) {
        cnt[x]++;
    }
    for (auto&& x: a) {
        st.insert(-x);
    }
    std::map<i64, int> merge2, merge3;
    while (!st.empty()) {
        auto x = -*st.begin();
        st.erase(st.begin());

        if (x == 1) {
            break;
        }

        if (cnt[x] > req[x]) {
            std::cout << "No\n";
            return;
        }

        i64 r = req[x] - cnt[x];
        if (r == 0)
            continue;
        if (x % 3) {
            req[x / 2] += r * 2;
            st.insert(x / 2);
            merge2[x / 2] += r;
        }
        else if (x % 2) {
            req[x / 3] += r * 3;
            st.insert(x / 3);
            merge3[x / 3] += r;
        }
        else {
            i64 r2 = std::max<i64>(0, (cnt[x / 2] - req[x / 2] + 1) / 2);
            if (r < r2) {
                std::cout << "No\n";
                return;
            }
            req[x / 2] += r2 * 2;
            req[x / 3] += (r - r2) * 3;
            merge2[x / 2] += r2;
            merge3[x / 3] += r - r2;
            st.insert(x / 2);
            st.insert(x / 3);
        }
    }
    if (cnt[1] != req[1]) {
        std::cout << "No\n";
        return;
    }
    std::cout << "Yes\n";
    std::map<i64, std::vector<int>> Is;
    for (int i = 0; i < n; i++) {
        Is[a[i]].push_back(i);
    }
    std::vector<std::vector<int>> ans;
    for (auto&& [k, v]: req) {
        int i = 0;
        while (merge2[k]--) {
            int x = Is[k][i++];
            int y = Is[k][i++];
            ans.push_back({2, x + 1, y + 1});
            Is[k * 2].push_back(std::min({x + 1, y + 1}) - 1);
        }
        while (merge3[k]--) {
            int x = Is[k][i++];
            int y = Is[k][i++];
            int z = Is[k][i++];
            ans.push_back({3, x + 1, y + 1, z + 1});
            Is[k * 3].push_back(std::min({x + 1, y + 1, z + 1}) - 1);
        }
    }
    std::cout << ans.size() << '\n';
    for (auto&& ans: ans) {
        for (auto&& ans: ans) {
            std::cout << ans << ' ';
        }
        std::cout << '\n';
    }
}
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}