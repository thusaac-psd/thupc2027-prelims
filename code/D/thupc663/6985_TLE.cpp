#include <bits/stdc++.h>

using std::cin;
using std::cout;

constexpr int N = 4e6 + 1, Ns = N + 4, LogN = 23;

int T, n, p[Ns], q[Ns], pre[Ns], cnt[LogN][Ns], rev[LogN][Ns];
std::vector<std::pair<int, int>> st[Ns * 2];

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  for (int k = 1; (1 << k) <= N; ++k) {
    for (int i = 0; i < (1 << (k - 1)); ++i) {
      rev[k][i] = rev[k - 1][i] << 1;
      rev[k][i | (1 << (k - 1))] = rev[k][i] | 1;
    }
  }
  for (int i = 1; i <= N; ++i)
    for (int k = 1; (1 << k) <= N; ++k)
      if (rev[k][i]) st[N + i - rev[k][i]].emplace_back(i, k);
  for (cin >> T; T--;) {
    cin >> n;
    for (int k = 0; (1 << k) <= n; ++k) std::fill(cnt[k], cnt[k] + n + 1, 0);
    for (int i = 1; i <= n; ++i) {
      cin >> p[i];
      q[p[i]] = i;
      pre[i] = pre[i - 1] + (i == p[i]);
      if (i == p[i])
        for (int k = 0; (1 << k) <= n; ++k) ++cnt[k][i];
    }
    for (int i = 1; i <= n; ++i)
      for (auto&& [d, k] : st[N + i - q[i]])
        if (d < i)
          ++cnt[k][i - d];
        else
          break;
    int Ans = pre[n];
    for (int k = 0; (1 << k) <= n; ++k)
      for (int i = 1; i + (1 << k) - 1 <= n; ++i)
        Ans = std::max(
            Ans, pre[n] - (pre[i + (1 << k) - 1] - pre[i - 1]) + cnt[k][i]);
    cout << Ans << '\n';
  }
}