# include <bits/stdc++.h>

int main() {
  using namespace std;
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  string ans;
  for (int i = 1; i <= t; ++i) {
    string a, b;
    cin >> a >> b;
    array<int, 26> ca{}, cb{};
    for (char const a: a) ca[a - 'a'] ^= 1;
    for (char const b: b) cb[b - 'a'] ^= 1;
    ans += ca == cb ? '1' : '0';
  }
  cout << ans << endl;
}
