#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

using u128 = unsigned __int128;
using i128 = __int128;

std::array<i64, 3> F(i64 x) {
    i64 X = 1, Y = 1;
    while (x % 2 == 0) {
        X += 1;
        x /= 2;
    }
    while (x % 3 == 0) {
        Y += 1;
        x /= 3;
    }
    return {x, X, Y};
}

i64 ceil3(i64 x) {
    if (x >= 0) {
        return (x + 2) / 3;
    } else {
        return x / 3;
    }
}

void solve() {
    int n;
    std::cin >> n;

    std::vector<i64> a(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
    }

    i64 S = std::accumulate(a.begin(), a.end(), 0LL);

    auto [base, X, Y] = F(S);

    std::vector f(X + 1, std::vector<i64>(Y + 1)), g = f;
    std::vector pos(X + 1, std::vector<std::vector<int>>(Y + 1));
    for (int i = 0; i < n; i++) {
        auto [nbase, nx, ny] = F(a[i]);

        if (nbase != base || nx > X || ny > Y) {
            std::cout << "No\n";
            return;
        }

        pos[nx][ny].push_back(i);
    }

    for (int i = 1; i <= X; i++) {
        for (int j = 1; j <= Y; j++) {
            int c = pos[i][j].size() + f[i - 1][j] + g[i][j - 1];

            if (i == X && j == Y) {
                if (c != 1) {
                    std::cout << "No\n";
                    return;
                }
            } else if (i == X) {
                if (c % 3) {
                    std::cout << "No\n";
                    return;
                }
                g[i][j] = c / 3;
            } else if (j == Y) {
                if (c % 2) {
                    std::cout << "No\n";
                    return;
                }
                f[i][j] = c / 2;
            } else {
                g[i][j] = (c % 2 + 2) % 2;
                f[i][j] = (c - 3 * g[i][j]) / 2;
            }
        }
    }

    std::vector h(X + 1, std::vector<i64>(Y + 1));
    for (int i = X - 1; i > 0; i--) {
        for (int j = 1; j < Y; j++) {
            h[i][j] = std::max(2 * h[i + 1][j] - g[i + 1][j], ceil3(h[i][j - 1] - f[i][j]));
        }
    }

    for (int i = 1; i <= X; i++) {
        for (int j = 1; j <= Y; j++) {
            f[i][j] += 3 * h[i][j] - h[i][j - 1];
            g[i][j] += h[i - 1][j] - 2 * h[i][j];
            if (f[i][j] < 0 || g[i][j] < 0) {
                std::cout << "No\n";
                return;
            }
        }
    }

    std::vector<std::array<int, 4>> ans;
    for (int i = 1; i <= X; i++) {
        for (int j = 1; j <= Y; j++) {
            auto &vec = pos[i][j];

            for (int k = 0; k < f[i][j]; k++) {
                int x = vec.back();
                vec.pop_back();

                int y = vec.back();
                vec.pop_back();

                ans.push_back({2, x + 1, y + 1, 0});
                pos[i + 1][j].push_back(std::min(x, y));
            }
            for (int k = 0; k < g[i][j]; k++) {
                int x = vec.back();
                vec.pop_back();

                int y = vec.back();
                vec.pop_back();

                int z = vec.back();
                vec.pop_back();

                ans.push_back({3, x + 1, y + 1, z + 1});
                pos[i][j + 1].push_back(std::min({x, y, z}));
            }
        }
    }

    std::cout << "Yes\n";

    std::cout << ans.size() << "\n";
    for (auto res : ans) {
        for (int i = 0; i <= res[0]; i++) {
            std::cout << res[i] << " \n"[i == res[0]];
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}
