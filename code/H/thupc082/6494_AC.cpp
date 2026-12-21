#include <bits/stdc++.h>
using namespace std;
#define int long long
constexpr int N = 2e6 + 9;
int n, a[N], ans;
vector<int> es[N];
int dfs(int x, int ff) {
  int mx = 0, f = abs(a[x]), g = abs(a[x]);
  for (int y : es[x]) {
    if (y ^ ff) {
      int p = dfs(y, x) + abs(a[x] - a[y]);
      mx = max(mx, p + abs(a[x]));
      if (p > f) g = f, f = p;
      else if (p > g) g = p;
    }
  }
  mx = max(mx, f + g), ans = max(ans, mx);
  return f;
}
signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int tt;
  cin >> tt;
  while (tt--) {
    cin >> n, ans = -0x3f3f3f3f3f3f3f3f;
    for (int i = 1; i <= n; ++i) cin >> a[i], es[i].clear();
    for (int i = 1, x, y; i < n; ++i) {
      cin >> x >> y;
      es[x].push_back(y), es[y].push_back(x);
    }
    dfs(1, 0);
    cout << ans / 2 << '\n';
  }
}