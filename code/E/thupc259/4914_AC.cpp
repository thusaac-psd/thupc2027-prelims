#include <bits/stdc++.h>
#include <cassert>
using namespace std;
constexpr int N = 5e5 + 5;

vector<pair<int, int>> vec;

// void solve(int l, int r) {
  // if (l >= r) return;
  // if (r - l <= 4) {
  //   int mid = (l + r) >> 1;
  //   vec.emplace_back(l, mid);
  //   solve(l, mid), solve(mid + 1, r);
  //   return;
  // }
  // if (r - l == 2) {
  //   vec.emplace_back(l, l);
  //   vec.emplace_back(l + 1, l + 1);
  //   return;
  // }
  // int lmid = l + (r - l) / 3;
  // int rmid = r - (r - l) / 3;
  // vec.emplace_back(l, rmid);
  // vec.emplace_back(lmid, r);
  // solve(l, lmid - 1);
  // solve(lmid, rmid);
  // solve(rmid + 1, r);
// }

void solve_main() {
  int n;
  cin >> n;
  int d = (n + 1) / 2;
  int half = n / 2;
  cout << d << '\n';
  for (int i = 1; i <= d; ++i) {
    // vec.emplace_back(i, i + half - 1);
    cout << i << ' ' << i + half - 1 << '\n';
  }

  cout.flush();
  string s;
  cin >> s;
  s = ' ' + s;
  if (s[1] == '1') {
    int k = 0;
    for (int i = 1; i <= d; ++i) {
      if (s[i] == '1') {
        k = i;
      } else {
        break;
      }
    }
    cout << k << '\n';
  } else if (s[d] == '1') {
    int k = 0;
    for (int i = d; i >= 1; --i) {
      if (s[i] == '1') {
        k = i;
      } else {
        break;
      }
    }
    cout << k + half - 1 << '\n';
  } else {
    cout << n << '\n';
  }
  // cout << vec.size() << '\n';
  // for (auto [l, r] : vec) {
  //   cout << l << ' ' << r << '\n';
  // }
}

int main() {
#ifdef LOCAL
  assert(freopen("test.in", "r", stdin));
  assert(freopen("test.out", "w", stdout));
#endif
  cin.tie(nullptr)->sync_with_stdio(false);
  int T = 1;
  // cin >> T;
  while (T--) {
    solve_main();
  }
  return 0;
}


