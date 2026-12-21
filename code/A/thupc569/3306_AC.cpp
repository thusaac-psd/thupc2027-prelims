#include <bits/stdc++.h>
#define int long long

using namespace std;
using Pii = pair<int, int>;

const int N = 1e6 + 5;

int t, s[26];
string a, b;

signed main() {
  cin.tie(0)->ios::sync_with_stdio(0);
  for (cin >> t; t--; fill(s, s + 26, 0)) {
    cin >> a >> b;
    for (int i = 0; i < a.size(); i++) {
      s[a[i] - 'a'] ^= 1;
    }
    for (int i = 0; i < b.size(); i++) {
      s[b[i] - 'a'] ^= 1;
    }
    cout << (!accumulate(s, s + 26, 0));
  }
  return 0;
}
/*
 */