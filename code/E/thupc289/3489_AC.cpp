// Copyright (C) since 2025 hanziwei
// All rights reserved

#include <bits/stdc++.h>

using i64 = long long;

int32_t main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    // std::cin >> T;
    T = 1;

    auto solve = [&]() -> void {
        int n;
        std::cin >> n;

        if (n == 1) {
            std::cout << "0\n";
            return;
        }

        int l = (n + 1) / 2, k = n - l;

        std::cout << l << "\n";
        for (int i = 0; i < l; ++i) {
            std::cout << i + 1 << " " << i + k << "\n";
        }
        std::cout << std::flush;

        std::string s;
        std::cin >> s;

        std::vector<int> d(n + 1);
        for (int i = 0; i < l; ++i) {
            int x = i, y = i + k;
            if (s[i] == '1') {
                ++d[x], --d[y];
            } else {
                ++d[0], --d[x], ++d[y];
            }
        }

        for (int i = 1; i <= n; ++i) {
            d[i] += d[i - 1];
        }
        for (int i = 0; i < n; ++i) {
            if (d[i] == l) {
                std::cout << i + 1 << "\n";
                return;
            }
        }
        assert(0);
    };

    for (int i = 0; i < T; ++i) {
        solve();
    }

    return 0;
}