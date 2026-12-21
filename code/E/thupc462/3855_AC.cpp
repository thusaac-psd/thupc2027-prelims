#include <bits/stdc++.h>
using namespace std;

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  int n; cin >> n;
  int m = n + 1 >> 1;
  cout << m << endl;
  for (int i = 1; i <= m; i++) cout << i << ' ' << i + m - 1 << endl;
  string s; cin >> s;
  int l = 1, r = n;
  for (int i = 0; i < s.size(); i++) {
    if (s[i] == '0') {
      if (i + 1 <= l && l <= i + m) l = i + m + 1;
      else if (i + 1 <= r && r <= i + m) r = i;
      continue;
    }
    l = max(l, i + 1), r = min(r, i + m);
  }
  assert(l == r);
  cout << l << endl;
  return 0;
}