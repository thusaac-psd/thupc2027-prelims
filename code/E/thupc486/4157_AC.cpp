#include <bits/stdc++.h>
using ll = long long;

const int maxn = 1e6 + 5;

int n;

int main() {
  using namespace std;
  ios::sync_with_stdio(false);
  cin.tie(0); cout.tie(0);

  cin >> n;
  int m = n / 2;
  cout << m + (n % 2) << '\n';
  string r;
  if (n & 1) {
    for (int i = 1, j = n - 1; i < j; ++i, --j) {
      cout << i << ' ' << j << '\n';
    }
    cout << 1 << ' ' << m << endl; // flush
    cin >> r; int res = 0;
    for (std::size_t i = 0; i < m; ++i) {
      if (r[i] == '1') ++res;
      else break;
    }
    if (r.back() == '0') res = n - res;
    cout << res << endl;
  } else {
    for (int i = 2, j = n - 1; i < j; ++i, --j) {
      cout << i << ' ' << j << '\n';
    }
    cout << 1 << ' ' << m << endl; // flush
    cin >> r; int res = 1;
    for (std::size_t i = 0; i + 1 < m; ++i) {
      if (r[i] == '1') ++res;
      else break;
    }
    if (r.back() == '0') res = n - res + 1;
    cout << res << endl;
  }

  cout.flush();
  return 0;
}
