#include <bits/stdc++.h>
using namespace std;

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

const int N = 2E5 + 5;

int n;
i64 a[N];
map<int, map<int, set<int>>> cnt;

auto Rep(i64 v) {
  int a = 0, b = 0;
  while (!(v % 2)) v /= 2, ++a;
  while (!(v % 3)) v /= 3, ++b;
  return tuple{a, b, v};
}

void Proc() {
  cin >> n, cnt.clear();
  set<i64> has;
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
    auto [x, y, r] = Rep(a[i]);
    cnt[x][y].insert(i), has.insert(r);
    // std::cerr << x << ' ' << y << '\n';
  }

  if (has.size() > 1) return void(cout << "No\n");

  int res = n;
  vector<tuple<int, int, int>> ops;
  while (res > 1) {
    // std::cerr << res << '\n';
    auto it = begin(cnt);
    auto itt = begin(it->second);
    int x = it->first, y = itt->first;
    auto s = itt->second;
    if (s.size() == 1) return void(cout << "No\n");
    it->second.erase(itt);
    if (it->second.empty()) cnt.erase(it);
    if (s.size() & 1) {
      int xx = *begin(s);
      s.erase(begin(s));
      int yy = *begin(s);
      s.erase(begin(s));
      int zz = *begin(s);
      s.erase(begin(s)), ops.emplace_back(xx, yy, zz);
      cnt[x][y + 1].insert(xx), res -= 2;
    }
    while (s.size()) {
      int xx = *begin(s);
      s.erase(begin(s));
      int yy = *begin(s);
      s.erase(begin(s)), ops.emplace_back(xx, yy, -1);
      cnt[x + 1][y].insert(xx), --res;
    }
  }

  cout << "Yes\n" << ops.size() << '\n';
  for (auto [x, y, z] : ops)
    if (~z)
      cout << "3 " << x << ' ' << y << ' ' << z << '\n';
    else
      cout << "2 " << x << ' ' << y << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) Proc();

  return 0;
}