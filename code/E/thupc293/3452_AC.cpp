#include <bits/stdc++.h>
int main() {
  int n;
  std::cin >> n;
  int m = (n + 1) / 2;
  printf("%d\n", m);
  for (int i = 1; i <= m; i++)
    printf("%d %d\n", i, i + m - 1);
  fflush(stdout);
  std::string res;
  std::cin >> res;
  int ans = 0;
  if (std::count(res.begin(), res.end(), 0) == m)
    ans = n;
  else if (res[0] == '1')
    ans = std::count(res.begin(), res.end(), '1');
  else
    ans = n - std::count(res.begin(), res.end(), '1') + (n % 2 == 1);
  printf("%d\n", ans), fflush(stdout);
  return 0;
}