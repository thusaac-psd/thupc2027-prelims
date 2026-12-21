#include <bits/stdc++.h>
using namespace std;
const int N = 100000;
string s;
int l[N + 5], r[N + 5];
int d[N + 5], e[N + 5];
int main() {
  int n; cin >> n;
  int t = (n + 1) / 2, len = n / 2;
  cout << t << endl;
  for (int i = 1; i <= t; i++) {
    cout << i << ' ' << i + len - 1 << endl;
    l[i] = i, r[i] = i + len - 1;
  }
  cin >> s;
  s = " " + s;
  int cnt = 0;
  for (int i = 1; i <= t; i++) {
    if (s[i] == '1') {
      d[l[i]]++, d[r[i] + 1]--;
      ++cnt;
    } else {
      e[l[i]]++, e[r[i] + 1]--;
    }
  }
  for (int i = 1; i <= n; i++) {
    d[i] += d[i - 1], e[i] += e[i - 1];
    if (e[i] == 0 && d[i] == cnt) {
      cout << i << endl;
      return 0;
    }
  }
  return 0;
} // g++ main.cpp -o main -std=c++14 -O2 -static -Wall -Wextra