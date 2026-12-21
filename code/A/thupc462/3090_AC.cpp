#include <bits/stdc++.h>
using namespace std;

void solve() {
  string a, b; cin >> a >> b;
  int s = 0, t = 0;
  for (auto i : a) s ^= (1 << i - 'a');
  for (auto i : b) t ^= (1 << i - 'a');
  cout << (s == t);
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  int T; cin >> T; while (T--) solve();
  return 0;
}