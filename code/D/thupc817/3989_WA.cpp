#include <bits/stdc++.h>

const int N = 4e6 + 7;

int G[22][N * 2];

int bitrev(int x, int k) {
    int res = 0;
    for (int i = 0; i < k; ++i)
        res = (res << 1) | (x & 1), x >>= 1;
    return res;
}

int n, a[N], b[N][22], c[N][22];

void solve() {
    std::cin >> n;
    memset(b, 0, (n + 1) * sizeof b[0]);
    memset(c, 0, (n + 1) * sizeof b[0]);
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
        for (int j = 0; j < 22; ++j)
            if (G[j][a[i] - i + N] && i - G[j][a[i] - i + N] > 0)
                ++b[i - G[j][a[i] - i + N]][j];
        if (a[i] == i) {
            ++ans;
            for (int j = 0; j < 22; ++j) {
                if (i - (1 << j) + 1 > 0)
                    c[1][0]++, --c[i - (1 << j) + 1][j];
                ++c[i + 1][j];
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < 22; ++j)
            c[i][j] += c[i - 1][j], ans = std::max(ans, b[i][j] + c[i][j]);
    std::cout << ans << '\n';
}

int main() {
    std::cin.tie(0), std::cout.tie(0), std::ios::sync_with_stdio(false);

    for (int i = 0; i < 22; ++i)
        for (int j = 0; j < (1 << i); ++j)
            G[i][bitrev(j, i) - j + N] = j;
    int t;
    std::cin >> t;
    while (t--)
        solve();
    return 0;
}