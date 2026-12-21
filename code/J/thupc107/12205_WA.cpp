#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

int main() {
  cin.tie(0)->sync_with_stdio(0);
  int tt = 1;
  cin >> tt;
  for (; tt--;) {
    int n;
    string a;
    cin >> n >> a, a.insert(a.begin(), '#');
    bool rev = (a[1] == a[2]);
    if (rev) {
      reverse(a.begin() + 1, a.end());
    }
    if (a[n - 1] == a[n]) {
      vector<int> ans;
      int i = 1;
      for (; i <= n - 2;) {
        if (a[i] == '0') {
          ++i;
        } else if (a[i + 1] == '0') {
          ans.push_back(i + 1);
          ans.push_back(i + 2);
          i += 2;
        } else if (a[i + 2] == '0') {
          if (a[i + 3] == '0') {
            ans.push_back(i + 1), ans.push_back(i + 2);
            ans.push_back(i + 2), ans.push_back(i + 3);
            i += 4;
          } else {
            ans.push_back(i + 1), ans.push_back(i + 4);
            ans.push_back(i + 3), ans.push_back(i + 4);
            if (a[i + 4] == '0') {
              ans.push_back(i + 5);
              i += 5;
            } else {
              if (i + 6 <= n) {
                ans.push_back(i + 6);
              }
              i += 5;
            }
          }
        } else {
          ans.push_back(i + 1);
          i += 3;
        }
      }
      if (i == n - 1 && a[n] == '1') {
        ans.push_back(n);
      }
      cout << ans.size() << '\n';
      for (int i : ans) {
        cout << (rev ? n + 1 - i : i) << ' ';
      }
      cout << '\n';
      continue;
    }
    cout << -1 << '\n';
  }
  return 0;
}
/*
111111
110001
1101111
1101100 / 1101000

*/