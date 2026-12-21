/*
 __                          ______   __  __      ______   _____    ______
/\ \         __             /\  _  \ /\ \/\ \    /\__  _\ /\  __`\ /\__  _\
\ \ \___    /\_\     ____   \ \ \L\ \\ \ \/'/'   \/_/\ \/ \ \ \/\ \\/_/\ \/
 \ \  _ `\  \/\ \   /',__\   \ \  __ \\ \ , <       \ \ \  \ \ \ \ \  \ \ \
  \ \ \ \ \  \ \ \ /\__, `\   \ \ \/\ \\ \ \\`\      \_\ \__\ \ \_\ \  \_\ \__
   \ \_\ \_\ _\ \ \\/\____/    \ \_\ \_\\ \_\ \_\    /\_____\\ \_____\ /\_____\
    \/_/\/_//\ \_\ \\/___/      \/_/\/_/ \/_/\/_/    \/_____/ \/_____/ \/_____/
            \ \____/
             \/___/
*/

#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

constexpr int N = 2e5 + 5;

int n;
i64 a[N], dp[100][100], down[100][100], right[100][100];
std::priority_queue<int, std::vector<int>, std::greater<int>> f[100][100];
int c[N][2];

void sol() {
    std::cin >> n;
    i64 base = -1, sum = 0;
    for (int i = 1; i <= n; i++) {
        std::cin >> a[i];
        sum += a[i];
        c[i][0] = c[i][1] = 0;
    }
    for (int i = 1; i <= n; i++) {
        while (a[i] % 2 == 0) a[i] /= 2, c[i][0]++;
        while (a[i] % 3 == 0) a[i] /= 3, c[i][1]++;
        if (base > 0 && base != a[i]) {
            std::cout << "No\n";
            return;
        }
        if (base == -1) base = a[i];
    }
    int h = 0, w = 0;
    while (sum % 2 == 0) sum /= 2, h++;
    while (sum % 3 == 0) sum /= 3, w++;
    if (sum != base) {
        std::cout << "No\n";
        return;
    }
    for (int i = 0; i <= h; i++) {
        for (int j = 0; j <= w; j++) {
            dp[i][j] = down[i][j] = right[i][j] = 0;
            while (f[i][j].size()) f[i][j].pop();
        }
    }
    for (int i = n; i >= 1; i--) {
        if (c[i][0] > h || c[i][1] > w) {
            std::cout << "No\n";
            return;
        }
        dp[c[i][0]][c[i][1]]++;
        f[c[i][0]][c[i][1]].push(i);
    }
    auto calcNeed = [](i64 x, i64 r) -> i64 {
        i64 res = 0;
        if (x < 0) res += -x, x = 0;
        return res + (r - x % 3 + 3) % 3;
    };
    for (int j = 0; j <= w; j++) {
        int need = calcNeed(dp[h][j], j == w);
        for (int i = h; i >= 1; i--) {
            // std::cout << i << " " << j << " " << need << "\n";
            down[i - 1][j] = need;
            dp[i - 1][j] -= need * 2;
            dp[i][j] += need;
            need = calcNeed(dp[i - 1][j], 0);
        }
        for (int i = 0; i <= h; i++) {
            if (dp[i][j] < 0) {
                std::cout << "No\n";
                return;
            }
            right[i][j] = dp[i][j] / 3;
            dp[i][j + 1] += dp[i][j] / 3;
            dp[i][j] = 0;
        }
    }
    std::vector<std::vector<int>> op;
    auto move = [&](int i, int j, int ii, int jj, int num) -> void {
        f[ii][jj].push(f[i][j].top());
        op.push_back({num});
        while (num--) {
            op.back().push_back(f[i][j].top());
            f[i][j].pop();
        }
    };
    std::cout << "Yes\n";
    for (int j = 0; j <= w; j++) {
        for (int i = 0; i < h; i++) {
            while (down[i][j]--) move(i, j, i + 1, j, 2);
        }
        for (int i = 0; i <= h; i++) {
            if (j == w && i == h) continue;
            while (right[i][j]--) move(i, j, i, j + 1, 3);
        }
    }
    std::cout << op.size() << "\n";
    for (auto i : op) {
        for (int j = 0; j < (int)i.size(); j++) {
            std::cout << i[j] << " \n"[j == (int)i.size() - 1];
        }
    }
}

int main() {
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int T = 1;
    std::cin >> T;
    while (T--) sol();

    return 0;
}
