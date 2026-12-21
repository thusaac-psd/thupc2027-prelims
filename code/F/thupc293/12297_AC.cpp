#include <bits/stdc++.h>
using ll = long long;
using i128 = __int128_t;
constexpr int N = 2e5 + 10, X = 62, Y = 40;
int n; ll a[N]; int p2[N], p3[N];
int H, W; i128 cnt[X][Y], need[X][Y], up[X][Y], left[X][Y];
std::vector<int> id[X][Y];
inline void solve(int tt) {
  scanf("%d", &n);
  for (int i = 1; i <= n; i++)
    scanf("%lld", &a[i]);
  ll s = std::accumulate(a + 1, a + n + 1, 0ll);
  H = 0, W = 0;
  for (int i = 1; i <= n; i++) {
    if (s % a[i]) return puts("No"), void();
    a[i] = s / a[i], p2[i] = p3[i] = 0;
    while (a[i] % 2 == 0) a[i] /= 2, p2[i]++;
    while (a[i] % 3 == 0) a[i] /= 3, p3[i]++;
    if (a[i] > 1) return puts("No"), void();
    H = std::max(H, p2[i]), W = std::max(W, p3[i]);
  }
  for (int i = 0; i <= H; i++)
    for (int j = 0; j <= W; j++)
      cnt[i][j] = need[i][j] = 0, up[i][j] = left[i][j] = 0;
  for (int i = 1; i <= n; i++)
    cnt[p2[i]][p3[i]]++;
  for (int j = 0; j <= W; j++) {
    for (int i = H; i; i--) {
      if (j) cnt[i][j] -= need[i][j - 1] * 3, left[i][j] = need[i][j - 1];
      if (cnt[i][j] < 0) need[i][j] = -cnt[i][j];
      else need[i][j] = cnt[i][j] % 2, up[i][j] = (cnt[i][j] + 1) / 2, cnt[i - 1][j] += up[i][j];
    }
  }
  for (int i = 1; i <= H; i++)
    if (need[i][W])
      return puts("No"), void();
  for (int j = W; j; j--) {
    if (cnt[0][j] % 3)
      return puts("No"), void();
    left[0][j] = cnt[0][j] / 3, cnt[0][j - 1] += left[0][j];
  }
  puts("Yes");
  std::vector<std::vector<int>> ans;
  for (int i = 0; i <= H; i++)
    for (int j = 0; j <= W; j++)
      id[i][j].clear();
  for (int i = 1; i <= n; i++)
    id[p2[i]][p3[i]].push_back(i);
  for (int i = H; ~ i; i--)
    for (int j = W; ~ j; j--) {
      while (left[i][j]--) {
        int mn = n + 1;
        ans.push_back({});
        for (int t = 0; t < 3; t++) {
          int x = id[i][j].back();
          id[i][j].pop_back();
          ans.back().push_back(x), mn = std::min(mn, x);
        }
        id[i][j - 1].push_back(mn);
      }
      while (up[i][j]--) {
        int mn = n + 1;
        ans.push_back({});
        for (int t = 0; t < 2; t++) {
          int x = id[i][j].back();
          id[i][j].pop_back();
          ans.back().push_back(x), mn = std::min(mn, x);
        }
        id[i - 1][j].push_back(mn);
      }
    }
  printf("%zu\n", ans.size());
  for (auto vec : ans) {
    printf("%zu ", vec.size());
    for (int x : vec) printf("%d ", x);
    puts("");
  }
}
int main() {
  int tn; scanf("%d", &tn);
  for (int tt = 1; tt <= tn; tt++)
    solve(tt);
  return 0;
}