#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
const int N = 2e5 + 5;

int n; i64 a[N];
vector<int> p[64][64];

void mian() {
  F(i, 0, 63) F(j, 0, 63) { vector<int> vec; p[i][j].swap(vec); }
  cin >> n;
  F(i, 1, n) cin >> a[i];
  i64 g = 0, X = 0, Y = 0;
  F(i, 1, n) g += a[i];
  while (g % 2 == 0) g /= 2, ++X;
  while (g % 3 == 0) g /= 3, ++Y;
  F(i, 1, n) {
    i64 h = a[i]; int x = 0, y = 0;
    while (h % 2 == 0) h /= 2, ++x;
    while (h % 3 == 0) h /= 3, ++y;
    if (g != h) return cout << "No\n", void();
    p[x][y].push_back(i);
  }
  vector<vector<int>> ans;
  F(x, 0, X) F(y, 0, Y) {
    auto &q = p[x][y]; int t = q.size();
    sort(q.begin(), q.end());
    if (x == X && y == Y) { if (t != 1) return cout << "No\n", void(); break; }
    if (x == X) {
      if (t % 3 != 0) return cout << "No\n", void();
      F(i, 1, t / 3)
        ans.push_back({q[i * 3 - 3], q[i * 3 - 2], q[i * 3 - 1]}), p[x][y + 1].push_back(q[i * 3 - 3]);
    }
    else if (t & 1) {
      if (t == 1) return cout << "No\n", void();
      if (y == Y) return cout << "No\n", void();
      ans.push_back({q[0], q[1], q[2]}), p[x][y + 1].push_back(q[0]);
      F(i, 1, (t - 3) / 2)
        ans.push_back({q[i * 2 + 1], q[i * 2 + 2]}), p[x + 1][y].push_back(q[i * 2 + 1]);
    }
    else {
      F(i, 1, t / 2)
        ans.push_back({q[i * 2 - 2], q[i * 2 - 1]}), p[x + 1][y].push_back(q[i * 2 - 2]);
    }
  }
  cout << "Yes\n";
  cout << ans.size() << "\n";
  for (auto vec : ans) {
    cout << vec.size() << " ";
    for (int x : vec) cout << x << " ";
    cout << "\n";
  }
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int _; cin >> _; while (_--) mian();
  return 0;
}