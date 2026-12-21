#include <iostream>
#define _1 (__int128)1

using namespace std;
using ll = long long;
using pii = pair<int, int>;

void FileIO (const string s) {
  freopen((s + ".in").c_str(), "r", stdin);
  freopen((s + ".out").c_str(), "w", stdout);
}

int TestCase, cnt[30], n, m;
string s, t;

void Solve () {
  for (int i = 0; i < 26; i++) cnt[i] = 0;
  // ⬆ SolveClear ⬆
  cin >> s >> t, n = s.size(), m = t.size();
  for (int i = 0; i < n; i++) cnt[s[i] - 'a']++;
  for (int i = 0; i < m; i++) cnt[t[i] - 'a']++;
  for (int i = 0; i < 26; i++) if (cnt[i] % 2) {
    cout << 0;
    return ;
  }
  cout << 1;
}

signed main () {
  ios::sync_with_stdio(0), cin.tie(0);
  // FileIO("");
  // Solve();
  for (cin >> TestCase; TestCase--; Solve()) {}
  return 0;
}