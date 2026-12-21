#include <bits/stdc++.h>
using namespace std;

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

const int N = 2E5 + 5;

int n;
i64 a[N];
set<int> cur[61][41];
auto Rep(i64 v) {
  int a = 0, b = 0;
  while (!(v % 2)) v /= 2, ++a;
  while (!(v % 3)) v /= 3, ++b;
  return tuple{a, b, v};
}

void Proc() {
  cin >> n;
  for (int i = 0; i <= 60; ++i)
    for (int j = 0; j <= 40; ++j) cur[i][j].clear();
  set<i64> has;
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
    auto [x, y, r] = Rep(a[i]);
    cur[x][y].insert(i), has.insert(r);
  }

  if (has.size() > 1) return void(cout << "No\n");
  vector<tuple<int, int, int>> ops;
  int res = n;

  int sp = -1;
  for (int x = 0; x <= 60; ++x)
    for (int y = 0; y <= 40; ++y)
      if (cur[x][y].size()) sp = x;

  for (int x = 0; x <= 60 && res > 1; ++x) {
    static int carry[41];
    fill(carry, carry + 41, 0);
    for (int y = 40; y; --y) {
      int cnt = int(cur[x][y].size()) - carry[y];
      if (cnt < -n - 2) return void(cout << "No\n");
      if (cnt < 0)
        carry[y - 1] -= cnt * 3;
      else if (cnt & 1)
        carry[y - 1] += 3;
    }
    if (int cnt = int(cur[x][0].size()) - carry[0]; cnt < 0 || cnt % 2 == 1) {
      if (x < sp) return void(cout << "No\n");
      fill(carry, carry + 41, 0);
      bool fst = true;
      for (int y = 40; y; --y) {
        int cnt = int(cur[x][y].size()) - carry[y];
        if (cur[x][y].size() && fst) --cnt, fst = false;
        if (cnt < -n - 2) return void(cout << "No\n");
        if (cnt < 0)
          carry[y - 1] -= cnt * 3;
        else if (cnt & 1)
          carry[y - 1] += 3;
      }
      int cntt = int(cur[x][0].size()) - carry[0];
      if (cur[x][0].size() && fst) --cntt;
      if (cntt < 0 || cntt % 2 == 1) return void(cout << "No\n");
    }
    // std::cerr << x << "HH\n";
    for (int y = 0; y <= 40; ++y) {
      int cnt = cur[x][y].size() - carry[y];
      // std::cerr << carry[y] << ' ' << cnt << "FF\n";
      while (carry[y] >= 3) {
        int xx = *begin(cur[x][y]);
        cur[x][y].erase(begin(cur[x][y]));
        int yy = *begin(cur[x][y]);
        cur[x][y].erase(begin(cur[x][y]));
        int zz = *begin(cur[x][y]);
        cur[x][y].erase(begin(cur[x][y]));
        res -= 2, ops.emplace_back(xx, yy, zz), carry[y] -= 3;
        cur[x][y + 1].insert(xx);
      }
      while (cnt >= 2) {
        int xx = *begin(cur[x][y]);
        cur[x][y].erase(begin(cur[x][y]));
        int yy = *begin(cur[x][y]);
        cur[x][y].erase(begin(cur[x][y]));
        --res, cnt -= 2, ops.emplace_back(xx, yy, -1);
        cur[x + 1][y].insert(xx);
      }
    }
    // std::cerr << x << "GG\n";
  }

  cout << "Yes\n" << ops.size() << '\n';
  for (auto [x, y, z] : ops)
    if (~z) {
      cout << "3 " << x << ' ' << y << ' ' << z << '\n';
      assert(a[x] == a[y] && a[y] == a[z]);
      a[x] *= 3, a[y] = a[z] = 0;
    } else {
      cout << "2 " << x << ' ' << y << '\n';
      assert(a[x] == a[y]);
      a[x] *= 2, a[y] = 0;
    }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) Proc();

  return 0;
}