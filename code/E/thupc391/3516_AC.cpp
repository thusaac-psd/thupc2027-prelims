#include <bits/stdc++.h>
using namespace std;

#define vec vector

int main() {
  int n;
  cin >> n;
  if (n == 1) {
    cout << "0\n";
    cout << "1\n";
  }
  else {
    int h1 = n / 2, h2 = (n + 1) / 2;
    vec<pair<int, int>> seg(h2 + 1);
    cout << h2 << "\n";
    for (int i = 1; i <= h2; ++i) {
      seg[i] = {i, i + h1 - 1};
      cout << i << " " << i + h1 - 1 << "\n";
    }
    int l = 1, r = n;
    for (int i = 1; i <= h2; ++i) {
      char c;
      cin >> c;
      auto [cl, cr] = seg[i];
      if (c == '1') {
        l = max(l, cl);
        r = min(r, cr);
      }
      else {
        if (cl > l) r = min(r, cl - 1);
        if (cr < r) l = max(l, cr + 1);
      }
    }
    assert(l == r);
    cout << l << "\n";
  }
  return 0;
}
