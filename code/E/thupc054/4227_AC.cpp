#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int ll
const int N = 1e5 + 7;
int n, m;
signed main() {
  cin >> n;
  m = n + 1 >> 1;
  cout << m << '\n';
  for (int i = 1; i <= m; ++ i) {
    cout << i + 1 << ' ' << min(i + m, n) << '\n';
  }
  cout << flush;
  string s;
  cin >> s;
  int L = 0, R = 0;
  for (int i = 1; i <= m; ++ i) {
    if (s[i - 1] == '1') {
      if (!L) {
        L = i;
      }
      R = i;
    }
  }
  if (!L) {
    cout << 1 << '\n';
    return 0;
  }
  if (L == 1) {
    cout << R + 1 << '\n';
  } else {
    cout << L + m << '\n'; 
  }
  cout << flush;
  return 0;
}