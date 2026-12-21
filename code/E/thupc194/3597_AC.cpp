#include <bits/stdc++.h>
using namespace std;

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

int n;
string ans;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n;
  if (n == 2) {
    cout << "1\n1 1\n", cout.flush();
    cin >> ans;
    cout << (ans[0] == '1' ? 1 : 2) << '\n', cout.flush(), exit(0);
  }

  if (n == 3) {
    cout << "2\n1 1\n2 2\n", cout.flush();
    cin >> ans;
    if (ans[0] == '1') cout << "1\n", cout.flush(), exit(0);
    if (ans[1] == '1') cout << "2\n", cout.flush(), exit(0);
    cout << "3\n", cout.flush(), exit(0);
  }

  int m = (n + 1) / 2;
  cout << m << '\n';
  cout << "1 2\n";
  for (int i = 2; i < m; ++i) cout << (i - 1) * 2 << ' ' << i * 2 << '\n';
  cout << (m - 1) * 2 << ' ' << n - 1 << '\n', cout.flush();
  cin >> ans;
  if (ans[0] == '1') {
    if (ans[1] == '1') cout << "2\n", cout.flush(), exit(0);
    cout << "1\n", cout.flush(), exit(0);
  }

  int p = 0;
  while (p < ans.size() && ans[p] == '0') ++p;
  if (p == ans.size()) cout << n << '\n', cout.flush(), exit(0);

  if (p + 1 < ans.size() && ans[p + 1] == '1')
    cout << (p + 1) * 2 << '\n', cout.flush(), exit(0);
  cout << p * 2 + 1 << '\n', cout.flush();

  return 0;
}