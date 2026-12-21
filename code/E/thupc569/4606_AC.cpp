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
  cout << (n + 1) / 2 << endl;
  for (int i = 1; i <= (n + 1) / 2; i++) {
    cout << i << ' ' << i + n / 2 - 1 << endl;
  }
  cin >> s;
  for (int i = 0; i < s.size() - 1; i++) {
    if (s[i] != s[i + 1]) {
      if (s[i] == '1') {
        cout << i + 1 << endl;
      } else {
        cout << i + n / 2 + 1 << endl;
      }
      return 0;
    }
  }
  cout << (s[0] == '0' ? n : n / 2) << endl;
  return 0;
}
/*
 */