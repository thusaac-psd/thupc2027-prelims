#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  cin >> T;
  string ans;
  while (T--) {
    string s, t;
    cin >> s >> t;
    vector<int> cnt1(26, 0), cnt2(26, 0);
    for (int i = 0; i < s.size(); ++i)
      ++cnt1[s[i] - 'a'];
    for (int i = 0; i < t.size(); ++i)
      ++cnt2[t[i] - 'a'];
    bool flg = 1;
    for (int i = 0; i < 26; ++i)
      flg &= cnt1[i] % 2 == cnt2[i] % 2;
    if (flg) ans += '1';
    else ans += '0';
  }
  cout << ans << '\n';
  return 0;
}