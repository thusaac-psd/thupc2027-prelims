#include <bits/stdc++.h>
#define int long long
using pii = std::pair< int, int >;
const int N = 1e6 + 5;
std::string S, T;
int cntS[N], cntT[N];
signed main() {
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int te; std::cin >> te; while (te--) {
    int n, m;
    std::cin >> S >> T;
    if (T.size() > S.size()) std::swap(S, T);
    n = S.size(), m = T.size();
    S = " " + S, T = " " + T;
    if (std::abs(n - m) & 1) { std::cout << "0"; continue; }
    for (int i = 1; i <= 26; ++i) cntS[i] = cntT[i] = 0;
    for (int i = 1; i <= n; ++i) ++cntS[S[i] - 'a' + 1];
    for (int i = 1; i <= m; ++i) ++cntT[T[i] - 'a' + 1];
    bool fl = 0;
    for (int i = 1; i <= 26; ++i) if ((cntS[i] & 1) != (cntT[i] & 1))
      { std::cout << "0", fl = 1; break; }
    if (!fl) std::cout << "1";
  }
  std::cout << "\n";
  return 0;
}