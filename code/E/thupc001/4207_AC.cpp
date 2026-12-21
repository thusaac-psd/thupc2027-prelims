# include <bits/stdc++.h>

int main() {
  using namespace std;
  int n;
  cin >> n;
  vector<pair<int, int>> q;
  for (int i = 1; i <= (n + 1) / 2; ++i)
    q.emplace_back(i, i + ((n - 1) / 2));
  cout << q.size() << endl;
  for (auto const& [l, r]: q)
    cout << l << ' ' << r << endl;
  string a;
  cin >> a;
  if (a.front() == '1' && a.back() == '1')
    return cout << (n + 1) / 2 << endl, 0;
  if (a.front() == '1')
    return  cout << a.find('0') << endl, 0;
  if (a.back() == '1')
    return cout << (n + 1) / 2 + a.find('1') << endl, 0;
  if (a.front() == '0' && a.back() == '0')
    return cout << n << endl, 0;
}
