#include <bits/stdc++.h>
#define int long long

using namespace std;
using Pii = pair<int, int>;

const int N = 1e6 + 5;

int n;
string s;

signed main() {
  cin.tie(0)->ios::sync_with_stdio(0);
  cin >> n;
  cout << n - 1 << endl;
  for (int i = 1; i < n; i++) {
    cout << i << ' ' << i << endl;
  }
  cin >> s;
  for (int i = 0; i < n - 1; i++) {
    if (s[i] == '1') {
      cout << i + 1 << endl;
      return 0;
    }
  }
  cout << n << endl;
  return 0;
}
/*
 */