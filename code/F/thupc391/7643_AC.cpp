#include <bits/stdc++.h>
using namespace std;

#define vec vector
#define int long long

void solve() {
  int n;
  cin >> n;
  vec<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  int sum = accumulate(a.begin() + 1, a.end(), 0ll);
  array<array<int, 100>, 100> mat{};
  array<array<vec<int>, 100>, 100> bak{};
  for (int i = 1; i <= n; ++i) {
    if (sum % a[i]) {
      cout << "No\n";
      return;
    }
    int d = sum / a[i];
    int x = 0, y = 0;
    while (d % 2 == 0) ++x, d /= 2;
    while (d % 3 == 0) ++y, d /= 3;
    if (d != 1) {
      cout << "No\n";
      return;
    }
    ++mat[x][y];
    // cerr << complex<int>(x, y) << endl;
    bak[x][y].emplace_back(i);
  }
  array<array<int, 100>, 100> ret{};
  array<array<int, 100>, 100> rig{}, up{};
  ret[0][0] = 1;
  int tot = 0;
  for (int x = 0; x < 99; ++x) {
    for (int y = 99; ~y; --y) {
      while (mat[x][y]) {
        int p = y;
        while (~p && !ret[x][p]) --p;
        if (p == -1) {
          cout << "No\n";
          return;
        }
        while (p < y) {
          assert(ret[x][p]);
          --ret[x][p];
          ++rig[x][p];
          ++tot;
          ret[x][p + 1] += 3;
          ++p;
        }
        assert(ret[x][y]);
        --ret[x][y];
        --mat[x][y];
      }
    }
    for (int y = 0; y < 100; ++y) {
      up[x][y] = ret[x][y];
      tot += ret[x][y];
      ret[x + 1][y] = ret[x][y] * 2;
      ret[x][y] = 0;
    }
  }

  cout << "Yes\n";
  cout << tot << "\n";
  auto merge = [&](vec<int> a) -> int {
    sort(a.begin(), a.end());
    cout << a.size();
    for (int x : a) cout << " " << x;
    cout << "\n";
    return a[0];
  };
  for (int x = 99; ~x; --x)
    for (int y = 99; ~y; --y) {
      if (x == 0 && y == 0) continue;
      auto &cur = bak[x][y];
      while (y && rig[x][y - 1]) {
        assert(cur.size() >= 3);
        bak[x][y - 1].emplace_back(merge({cur.end()[-3], cur.end()[-2], cur.end()[-1]}));
        cur.pop_back(), cur.pop_back(), cur.pop_back();
        --rig[x][y - 1];
      }
      while (x && up[x - 1][y]) {
        assert(cur.size() >= 2);
        bak[x - 1][y].emplace_back(merge({cur.end()[-2], cur.end()[-1]}));
        cur.pop_back(), cur.pop_back();
        --up[x - 1][y];
      }
    }
}

signed main() {
  ios::sync_with_stdio(false), cin.tie(nullptr);

  int t;
  cin >> t;
  for (int cas = 1; cas <= t; ++cas) {
    cerr << "case #" << cas << endl;
    solve();
  }

  cout.flush();
  return 0;
}
