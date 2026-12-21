#include <bits/stdc++.h>
using namespace std;
istream& fin = cin;
ostream& fout = cout;
using ui = unsigned int;
using uli = unsigned long long int;
using li = long long int;
auto main(void) -> int {
  ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
  ui n;
  fin >> n;
  fout << (n - 1) / 2 + 1 << '\n';
  fout << "1 " << n / 2 << '\n';
  for (ui i = 1; i < ((n + 1) / 2); ++i)
    fout << i + 1 << ' ' << n - i << '\n';
  fout << flush;
  string ans;
  fin >> ans;
  ui p = find(ans.begin() + 1, ans.end(), '0') - (ans.begin() + 1);
  fout << (ans[0] == '1' ? p + 1 : n - p) << endl;
  return 0;
}
