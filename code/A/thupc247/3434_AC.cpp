#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;

string a, b;
int t[26], s[26];

void mian() {
  cin >> a >> b;
  F(i, 0, 25) t[i] = s[i] = 0;
  for (char c : a) t[c - 'a'] ^= 1;
  for (char c : b) s[c - 'a'] ^= 1;
  F(i, 0, 25) if (t[i] != s[i]) return cout << "0", void();
  cout << "1";
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int _; cin >> _; while (_--) mian();
  return 0;
}