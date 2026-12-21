#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int kMaxN = 5e5 + 100;

int n, a[kMaxN];
string s;
bool f;

int main() {
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> n;
  if (n & 1) {
    cout << n / 2 + 1 << endl;
    for (int i = 1; i <= n / 2 + 1; i++) {
      cout << 1 + i << ' ' << i + n / 2 << endl;
    }
    cin >> s;
    for (char i : s) {
      f |= i == '1';
    }
    if (f) {
      if (s[0] == '1') {
        for (int i = 0; i <= n / 2; i++) {
          if (s[i] == '0') {
            cout << i + 1 << endl;
            return 0;
          }
        }
      } else {
        for (int i = 0; i <= n / 2; i++) {
          if (s[i] == '1') {
            cout << i + 1 + n / 2 << endl;
            return 0;
          }
        }
      }
    } else {
      cout << 1 << endl;
    }
  } else {
    cout << n / 2 << endl;
    for (int i = 1; i <= n / 2; i++) {
      cout << i << ' ' << i + n / 2 - 1 << endl;
    }
    cin >> s;
    for (char i : s) {
      f |= i == '1';
    }
    if (!f) {
      cout << n << endl;
      exit(0);
    }
    if (s[0] == '1') {
      for (int i = 0; i < n / 2; i++) {
        if (s[i] == '0') {
          cout << i << endl;
          return 0;
        }
      }
    } else {
      for (int i = 0; i < n / 2; i++) {
        if (s[i] == '1') {
          cout << i + n / 2 << endl;
          return 0;
        }
      }
    }
    cout << n / 2 << endl;
  }
  return 0;
}